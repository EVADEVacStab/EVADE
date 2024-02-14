#include "../pot_kernel.hpp"

// CPU computation.
template <typename Model>
struct PotFunctor<CPUDevice, Model> {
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

            output[iBatch] = Model::V(parameters, fields);
        }
    }
};

#define REGISTER_MODEL_POT_KERNEL_CPU(MODEL) \
  REGISTER_KERNEL_BUILDER( \
      Name(#MODEL "Potential").Device(DEVICE_CPU), \
      PotKernel<CPUDevice, MODEL>);
