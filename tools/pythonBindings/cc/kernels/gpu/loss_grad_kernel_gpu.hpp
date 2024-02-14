#ifdef GOOGLE_CUDA
#define EIGEN_USE_GPU

#include "../loss_grad_kernel.hpp"

// Define the CUDA kernel.
template <typename Model>
__global__ void LossGradCudaKernel(
    const float* rho, 
    const float* phi, 
    const float* parameters,
    const int* indices, 
    const float* falseVacuum,
    const float* lossOutput,
    const int* lossSign,
    const float* hesse,
    // 0 == default, 1 == boundary only, 2 == equation only
    const int* mode,
    float* output,
    const int nRho,
    const int nIndices
) {
    constexpr int nFields = Model::nFields();

    for (int flatIndex = blockIdx.x * blockDim.x + threadIdx.x; flatIndex < nRho*nIndices*nIndices; flatIndex += blockDim.x * gridDim.x) {
        const int iRho = flatIndex / (nIndices*nIndices);
        const int iField = (flatIndex % (nIndices*nIndices)) / nIndices;
        const int iDField = (flatIndex % (nIndices*nIndices)) % nIndices;

        float currentOutput = 0.0;

        // diagonal terms
        if (iField == iDField) {
            // boundary terms
            if (iRho == 0 && mode[0] != 2) {
                const float h = rho[1]-rho[0];
                const float dphidrho = (phi[nIndices+iDField] - phi[iDField])/h;
                currentOutput -= 2 * nRho * dphidrho / h;
            }
            // iRho == 1 gets the contribution from forward dirative at iRho == 0
            if (iRho == 1 && mode[0] != 2) {
                const float h = rho[1]-rho[0];
                const float dphidrho = (phi[nIndices+iDField] - phi[iDField])/h;
                currentOutput += 2 * nRho * dphidrho / h;
            }
            if (iRho == nRho - 1 && mode[0] != 2) {
                currentOutput += 2 * nRho * (phi[(nRho-1)*nIndices+iDField]-falseVacuum[iDField]);
            }

            // equation
            // contribution from iRho - 1
            if (rho[iRho-1] > MIN_RHO && iRho > 1 && mode[0] != 1) {
                const float h = (rho[iRho]-rho[iRho-2])/2;
                currentOutput += lossSign[(iRho-1)*nIndices+iDField]*2*sqrtf(lossOutput[(iRho-1)*nIndices+iDField]) * (1/h/h + 3/rho[iRho-1]/2/h);
            }
            // contribution from iRho + 1
            if (rho[iRho+1] > MIN_RHO && iRho < nRho - 2 && mode[0] != 1) {
                const float h = (rho[iRho+2]-rho[iRho])/2;
                currentOutput += lossSign[(iRho+1)*nIndices+iDField]*2*sqrtf(lossOutput[(iRho+1)*nIndices+iDField]) * (1/h/h - 3/rho[iRho+1]/2/h);
            }
            // contribution from iRho
            if (rho[iRho] > MIN_RHO && iRho > 0 && iRho < nRho - 1 && mode[0] != 1) {
                const float h = (rho[iRho+1]-rho[iRho-1])/2;
                currentOutput -= 2 * lossSign[iRho*nIndices+iDField]*2*sqrtf(lossOutput[iRho*nIndices+iDField])/h/h;
            }
        }

        // off diagonal terms
        if (mode[0] != 1) {
            const float hesseValue = hesse[iRho*nFields*nFields+indices[iField]*nFields+indices[iDField]];
            currentOutput -= lossSign[iRho*nIndices+iField]*2*sqrtf(lossOutput[iRho*nIndices+iField])*hesseValue;
        }
        
        // write output
        output[iRho*nIndices*nIndices+iField*nIndices+iDField] = currentOutput;
    }
}

// Define the GPU implementation that launches the CUDA kernel.
template <typename Model>
void LossGradFunctor<GPUDevice, Model>::operator()(
    const GPUDevice& d,
    const float* rho, 
    const float* phi, 
    const float* parameters,
    const int* indices, 
    const float* falseVacuum,
    const float* lossOutput,
    const int* lossSign,
    const float* hesse,
    const int* mode,
    float* output,
    const int nRho,
    const int nIndices
) {
    int nThreadsPerBlock = N_THREADS_PER_BLOCK;
    int nBlocks = 1 + (nRho - 1) / nThreadsPerBlock;
    LossGradCudaKernel<Model> <<<nBlocks, nThreadsPerBlock, 0, d.stream()>>>(
        rho, phi, parameters, indices, falseVacuum, lossOutput, lossSign, hesse, mode, output, nRho, nIndices
    );
}

#endif  // GOOGLE_CUDA

#define REGISTER_MODEL_LOSS_GRAD_KERNEL_GPU(MODEL) \
  extern template class LossGradFunctor<GPUDevice, MODEL>; \
  REGISTER_KERNEL_BUILDER( \
      Name(#MODEL "LossGrad").Device(DEVICE_GPU), \
      LossGradKernel<GPUDevice, MODEL>);

#define REGISTER_MODEL_LOSS_GRAD_KERNEL_GPU_XLA_OP(MODEL) \
  class XlaLossGradKernelGpu##MODEL : public XlaOpKernel { \
    public: \
        explicit XlaLossGradKernelGpu##MODEL(OpKernelConstruction* context) : XlaOpKernel(context) {} \
        void Compile(XlaOpKernelContext* ctx) override { \
        ::xla::XlaBuilder* const builder = ctx->builder(); \
        ::xla::XlaOp input0 = ctx->Input(0); \
        ::xla::XlaOp input1 = ctx->Input(1); \
        ::xla::XlaOp input2 = ctx->Input(2); \
        ::xla::XlaOp input3 = ctx->Input(3); \
        ::xla::XlaOp input4 = ctx->Input(4); \
        ::xla::XlaOp input5 = ctx->Input(5); \
        ::xla::XlaOp input6 = ctx->Input(6); \
        ::xla::XlaOp input7 = ctx->Input(7); \
        ::xla::XlaOp input8 = ctx->Input(8); \
        const int nRho = ctx->InputXlaShape(0).value().dimensions(0); \
        const int nIndices = ctx->InputXlaShape(3).value().dimensions(0); \
        std::string opaque = std::to_string(nRho) + ";" + std::to_string(nIndices); \
        ::xla::Shape outShape = ::xla::ShapeUtil::MakeShape(::xla::PrimitiveType::F32, {nRho, nIndices, nIndices}); \
        ::xla::XlaOp customCallOutput = builder->ReportErrorOrReturn( \
            ::xla::CustomCall( \
            builder, \
            "lossGradCustomCallGpu" #MODEL, \
            {input0, input1, input2, input3, input4, input5, input6, input7, input8}, \
            outShape, opaque \
            ) \
        ); \
        ctx->SetOutput(0, customCallOutput); \
        } \
    }; \
  REGISTER_XLA_OP(Name(#MODEL "LossGrad"), XlaLossGradKernelGpu##MODEL);
  
#define REGISTER_MODEL_LOSS_GRAD_KERNEL_GPU_XLA_TARGET(MODEL) \
  void lossGradCustomCallGpu##MODEL (CUstream stream, void** buffers, const char* opaque, size_t opaque_len) { \
    const float* rho = reinterpret_cast<const float*>(buffers[0]); \
    const float* phi = reinterpret_cast<const float*>(buffers[1]); \
    const float* parameters = reinterpret_cast<const float*>(buffers[2]); \
    const int* indices = reinterpret_cast<const int*>(buffers[3]); \
    const float* falseVacuum = reinterpret_cast<const float*>(buffers[4]); \
    const float* lossOutput = reinterpret_cast<const float*>(buffers[5]); \
    const int* lossOutputSign = reinterpret_cast<const int*>(buffers[6]); \
    const float* hesse = reinterpret_cast<const float*>(buffers[7]); \
    const int* mode = reinterpret_cast<const int*>(buffers[8]); \
    float* output = reinterpret_cast<float*>(buffers[9]); \
    int nRho = 0; \
        int nIndices = 0; \
        for (int i = 0; i < opaque_len; i++) { \
            if (opaque[i] == ';') { \
                nRho = nIndices; \
                nIndices = 0; \
                continue; \
            } \
            nIndices = nIndices*10 + (opaque[i] - '0'); \
        } \
    int nThreadsPerBlock = N_THREADS_PER_BLOCK; \
    int nBlocks = 1 + (nRho - 1) / nThreadsPerBlock; \
    LossGradCudaKernel<MODEL> <<<nBlocks, nThreadsPerBlock, 0, stream>>>( \
        rho, phi, parameters, indices, falseVacuum, lossOutput, lossOutputSign, hesse, mode, output, nRho, nIndices \
    ); \
  }; \
  XLA_REGISTER_CUSTOM_CALL_TARGET(lossGradCustomCallGpu##MODEL, "CUDA");
