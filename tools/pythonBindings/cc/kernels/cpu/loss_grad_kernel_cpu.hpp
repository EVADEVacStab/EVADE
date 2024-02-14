#include "../loss_grad_kernel.hpp"

#include "tensorflow/compiler/tf2xla/xla_op_kernel.h"

template <typename Model>
void computeLossGrad(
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

    // iterate over rho
    for (int iRho = 0; iRho < nRho; iRho++) {
        // first index is loss term index, second is derivative index
        float currentOutputs[nFields*nFields] = {0.0};
        for (int iDField = 0; iDField < nIndices; iDField++) {
            // boundary terms
            if (iRho == 0 && mode[0] != 2) {
                const float h = rho[1]-rho[0];
                const float dphidrho = (phi[nIndices+iDField] - phi[iDField])/h;
                currentOutputs[iDField*nIndices+iDField] -= 2 * nRho * dphidrho / h;
            }
            // iRho == 1 gets the contribution from forward dirative at iRho == 0
            if (iRho == 1 && mode[0] != 2) {
                const float h = rho[1]-rho[0];
                const float dphidrho = (phi[nIndices+iDField] - phi[iDField])/h;
                currentOutputs[iDField*nIndices+iDField] += 2 * nRho * dphidrho / h;
            }
            if (iRho == nRho - 1 && mode[0] != 2) {
                currentOutputs[iDField*nIndices+iDField] += 2 * nRho * (phi[(nRho-1)*nIndices+iDField]-falseVacuum[iDField]);
            }
            // equation
            // diagonal terms
            // contribution from iRho - 1
            if (rho[iRho-1] > MIN_RHO && iRho > 1 && mode[0] != 1) {
                const float h = (rho[iRho]-rho[iRho-2])/2;
                currentOutputs[iDField*nIndices+iDField] += lossSign[(iRho-1)*nIndices+iDField] *2*sqrtf(lossOutput[(iRho-1)*nIndices+iDField]) * (1/h/h + 3/rho[iRho-1]/2/h);
            }
            // contribution from iRho + 1
            if (rho[iRho+1] > MIN_RHO && iRho < nRho - 2 && mode[0] != 1) {
                const float h = (rho[iRho+2]-rho[iRho])/2;
                currentOutputs[iDField*nIndices+iDField] += lossSign[(iRho+1)*nIndices+iDField] *2*sqrtf(lossOutput[(iRho+1)*nIndices+iDField]) * (1/h/h - 3/rho[iRho+1]/2/h);
            }

            // contributions from iRho
            if (rho[iRho] > MIN_RHO && iRho > 0 && iRho < nRho - 1 && mode[0] != 1) {
                const float h = (rho[iRho+1]-rho[iRho-1])/2;
                currentOutputs[iDField*nIndices+iDField] -= 2 * lossSign[iRho*nIndices+iDField] *2*sqrtf(lossOutput[iRho*nIndices+iDField])/h/h;
                // off diagonal terms
                for (int iField = 0; iField < nIndices; iField++) {
                    const float hesseValue = hesse[iRho*nFields*nFields+indices[iField]*nFields+indices[iDField]];
                    currentOutputs[iField*nIndices+iDField] -= lossSign[iRho*nIndices+iField]*2*sqrtf(lossOutput[iRho*nIndices+iField])*hesseValue;
                }
            }
        }
        // write output
        for (int iField = 0; iField < nIndices; iField++) {
            for (int iDField = 0; iDField < nIndices; iDField++) {
                output[iRho*nIndices*nIndices+iField*nIndices+iDField] = currentOutputs[iField*nIndices+iDField];
            }
        }
    }
}

template <typename Model>
struct LossGradFunctor<CPUDevice, Model> {
    void operator()(
        const CPUDevice& d, 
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
        computeLossGrad<Model>(rho, phi, parameters, indices, falseVacuum, lossOutput, lossSign, hesse, mode, output, nRho, nIndices);
    }
};

#define REGISTER_MODEL_LOSS_GRAD_KERNEL_CPU(MODEL) \
  REGISTER_KERNEL_BUILDER( \
      Name(#MODEL "LossGrad").Device(DEVICE_CPU), \
      LossGradKernel<CPUDevice, MODEL>);
#define REGISTER_MODEL_LOSS_GRAD_KERNEL_CPU_XLA(MODEL) \
  class XlaLossGradKernelCpu##MODEL : public XlaOpKernel { \
    public: \
        explicit XlaLossGradKernelCpu##MODEL(OpKernelConstruction* context) : XlaOpKernel(context) {} \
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
        ::xla::Shape outShape = ::xla::ShapeUtil::MakeShape(::xla::PrimitiveType::F32, {nRho, nIndices, nIndices}); \
        ::xla::XlaOp customCallOutput = builder->ReportErrorOrReturn( \
            ::xla::CustomCall( \
            builder, \
            "lossGradCustomCallCpu" #MODEL, \
            {input0, input1, input2, input3, input4, input5, input6, input7, input8}, \
            outShape \
            ) \
        ); \
        ctx->SetOutput(0, customCallOutput); \
        } \
    }; \
  REGISTER_XLA_OP(Name(#MODEL "LossGrad"), XlaLossGradKernelCpu##MODEL); \
  void lossGradCustomCallCpu##MODEL (void* out, const void** in) { \
    const float* rho = reinterpret_cast<const float*>(in[0]); \
    const float* phi = reinterpret_cast<const float*>(in[1]); \
    const float* parameters = reinterpret_cast<const float*>(in[2]); \
    const int* indices = reinterpret_cast<const int*>(in[3]); \
    const float* falseVacuum = reinterpret_cast<const float*>(in[4]); \
    const float* lossOutput = reinterpret_cast<const float*>(in[5]); \
    const int* lossOutputSign = reinterpret_cast<const int*>(in[6]); \
    const float* hesse = reinterpret_cast<const float*>(in[7]); \
    const int* mode = reinterpret_cast<const int*>(in[8]); \
    int nRho = 1000; \
    int nIndices = 1; \
    float* output = reinterpret_cast<float*>(out); \
    computeLossGrad<MODEL>(rho, phi, parameters, indices, falseVacuum, lossOutput, lossOutputSign, hesse, mode, output, nRho, nIndices); \
  }; \
  XLA_REGISTER_CUSTOM_CALL_TARGET(lossGradCustomCallCpu##MODEL, "Host");
