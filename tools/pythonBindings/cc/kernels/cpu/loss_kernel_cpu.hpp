#include "../loss_kernel.hpp"

#include "tensorflow/compiler/tf2xla/xla_op_kernel.h"

template<typename Model>
void computeLoss(
    const float* rho, 
    const float* phi,
    const float* parameters, 
    const int* indices,
    const float* falseVacuum,
    // 0 == default, 1 == boundary only, 2 == equation only
    const int* mode,
    float* output,
    int* outputSign,
    float* hesseOutput,
    const int nRho,
    const int nIndices
) {
    constexpr int nFields = Model::nFields();
    // iterate over rho
    for (int iRho = 0; iRho < nRho; iRho++) {
        // outputs at i > nIndices are not used
        float currentOutputs[nFields] = {0.0};
        int currentOutputSigns[nFields] = {1};

        // get fields for this rho
        float fields[nFields] = {0.0};
        for (int iField = 0; iField < nIndices; iField++) {
            fields[indices[iField]] = phi[iRho*nIndices+iField];
        }

        // get hesse
        std::array<std::array<float, nFields>, nFields> hesse = Model::Vhess(parameters, fields);

        for (int iField = 0; iField < nIndices; iField++) {
            // for simplicity equation at boundary is ignored
            // left boundary
            if (iRho == 0 && mode[0] != 2) {
                const float h = rho[1]-rho[0];
                const float dphidrho = (phi[nIndices+iField] - phi[iField])/h;
                currentOutputs[iField] += nRho * powf(dphidrho, 2);

            }
            // right boundary
            else if (iRho == nRho - 1 && mode[0] != 2) {
                currentOutputs[iField] += nRho * powf(phi[(nRho-1)*nIndices+iField]-falseVacuum[iField], 2);
            }
            // central
            // avoid 1/rho divergence
            else if (rho[iRho] > MIN_RHO && mode[0] != 1) {
                // get gradient
                std::array<float, nFields> grad = Model::dV(parameters, fields);

                // equation loss
                const int previousFlatIndex = (iRho-1)*nIndices+iField;
                const int flatIndex = iRho*nIndices+iField;
                const int nextFlatIndex = (iRho+1)*nIndices+iField;
                
                const float h = (rho[iRho+1]-rho[iRho-1])/2;
                const float dphidrho = (phi[nextFlatIndex] - phi[previousFlatIndex])/2/h;
                const float d2phidrho2 = (phi[nextFlatIndex] - 2*phi[flatIndex] + phi[previousFlatIndex])/h/h;

                const float equation = d2phidrho2+3/rho[iRho]*dphidrho-grad[indices[iField]];

                currentOutputs[iField] += powf(equation, 2);
                currentOutputSigns[iField] = equation >= 0 ? 1 : -1;
            }
        }
        // write output
        for (int iField = 0; iField < nIndices; iField++) {
            output[iRho*nIndices+iField] = currentOutputs[iField];
            outputSign[iRho*nIndices+iField] = currentOutputSigns[iField];
        }
        // write hesse
        for (int iField = 0; iField < nFields; iField++) {
            for (int iDField = 0; iDField < nFields; iDField++) {
                hesseOutput[iRho*nFields*nFields+iField*nFields+iDField] = hesse[iField][iDField];
            }
        }
    }
};

template <typename Model>
struct LossFunctor<CPUDevice, Model> {
    void operator()(
        const CPUDevice& d, 
        const float* rho, 
        const float* phi,
        const float* parameters, 
        const int* indices,
        const float* falseVacuum,
        // 0 == default, 1 == boundary only, 2 == equation only
        const int* mode,
        float* output,
        int* outputSign,
        float* hesseOutput,
        const int nRho,
        const int nIndices
    ) {
        computeLoss<Model>(rho, phi, parameters, indices, falseVacuum, mode, output, outputSign, hesseOutput, nRho, nIndices);
    }
};

#define REGISTER_MODEL_LOSS_KERNEL_CPU(MODEL) \
    REGISTER_KERNEL_BUILDER( \
        Name(#MODEL "Loss").Device(DEVICE_CPU), \
        LossKernel<CPUDevice, MODEL> \
    );
#define REGISTER_MODEL_LOSS_KERNEL_CPU_XLA(MODEL) \
    class XlaLossKernelCpu##MODEL : public XlaOpKernel { \
    public: \
        explicit XlaLossKernelCpu##MODEL(OpKernelConstruction* context) : XlaOpKernel(context) {} \
        void Compile(XlaOpKernelContext* ctx) override { \
        ::xla::XlaBuilder* const builder = ctx->builder(); \
        ::xla::XlaOp input0 = ctx->Input(0); \
        ::xla::XlaOp input1 = ctx->Input(1); \
        ::xla::XlaOp input2 = ctx->Input(2); \
        ::xla::XlaOp input3 = ctx->Input(3); \
        ::xla::XlaOp input4 = ctx->Input(4); \
        ::xla::XlaOp input5 = ctx->Input(5); \
        const int nRho = ctx->InputXlaShape(0).value().dimensions(0); \
        const int nIndices = ctx->InputXlaShape(3).value().dimensions(0); \
        constexpr int nFields = MODEL::nFields(); \
        ::xla::Shape outShape = ::xla::ShapeUtil::MakeTupleShape({ \
            ::xla::ShapeUtil::MakeShape(::xla::PrimitiveType::F32, {nRho, nIndices}), \
            ::xla::ShapeUtil::MakeShape(::xla::PrimitiveType::S32, {nRho, nIndices}), \
            ::xla::ShapeUtil::MakeShape(::xla::PrimitiveType::F32, {nRho, nFields, nFields}) \
        }); \
        ::xla::XlaOp customCallOutput = builder->ReportErrorOrReturn( \
            ::xla::CustomCall( \
            builder, \
            "lossCustomCallCpu" #MODEL, \
            {input0, input1, input2, input3, input4, input5}, \
            outShape \
            ) \
        ); \
        ctx->SetOutput(0, ::xla::GetTupleElement(customCallOutput, 0)); \
        ctx->SetOutput(1, ::xla::GetTupleElement(customCallOutput, 1)); \
        ctx->SetOutput(2, ::xla::GetTupleElement(customCallOutput, 2)); \
        } \
    }; \
  REGISTER_XLA_OP(Name(#MODEL "Loss"), XlaLossKernelCpu##MODEL); \
  void lossCustomCallCpu##MODEL (void* out, const void** in) { \
    const float* rho = reinterpret_cast<const float*>(in[0]); \
    const float* phi = reinterpret_cast<const float*>(in[1]); \
    const float* parameters = reinterpret_cast<const float*>(in[2]); \
    const int* indices = reinterpret_cast<const int*>(in[3]); \
    const float* falseVacuum = reinterpret_cast<const float*>(in[4]); \
    const int* mode = reinterpret_cast<const int*>(in[5]); \
    int nRho = 1000; \
    int nIndices = 1; \
    void** outArray = reinterpret_cast<void**>(out); \
    float* output = reinterpret_cast<float*>(outArray[0]); \
    int* outputSign = reinterpret_cast<int*>(outArray[1]); \
    float* hesseOutput = reinterpret_cast<float*>(outArray[2]); \
    computeLoss<MODEL>(rho, phi, parameters, indices, falseVacuum, mode, output, outputSign, hesseOutput, nRho, nIndices); \
  }; \
  XLA_REGISTER_CUSTOM_CALL_TARGET(lossCustomCallCpu##MODEL, "Host");
