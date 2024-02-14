#include "../pot_grad_kernel.hpp"

// CPU computation.
template <typename Model>
struct PotGradFunctor<CPUDevice, Model> {
    void operator()(
        const CPUDevice& d, 
        const float* phi,
        const float* parameters, 
        const int* indices,
        float* output,
        const int nBatch,
        const int nIndices
    ) {
        
        constexpr int nFields = Model::nFields();

        // iterate over batch
        for (int iBatch = 0; iBatch < nBatch; iBatch++) {
            // get fields for this batch index
            float fields[nFields] = {0.0};
            for (int iField = 0; iField < nIndices; iField++) {
                fields[indices[iField]] = phi[iBatch*nIndices+iField];
            }

            std::array<float, nFields> grad = Model::dV(parameters, fields);

            for (int iField = 0; iField < nIndices; iField++) {
                output[iBatch*nIndices+iField] = grad[indices[iField]];
            }
        }
    }
};

#define REGISTER_MODEL_POT_GRAD_KERNEL_CPU(MODEL) \
  REGISTER_KERNEL_BUILDER( \
      Name(#MODEL "PotentialGrad").Device(DEVICE_CPU), \
      PotGradKernel<CPUDevice, MODEL>);

          