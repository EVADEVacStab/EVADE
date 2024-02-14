#ifdef GOOGLE_CUDA
#define EIGEN_USE_GPU

#include "../pot_kernel.hpp"

// Define the CUDA kernel.
template <typename Model>
__global__ void PotCudaKernel(
    const float* phi,
    const float* parameters, 
    const int* indices,
    float* output,
    const int nBatch,
    const int nIndices
) {
    constexpr int nFields = Model::nFields();

    for (int iBatch = blockIdx.x * blockDim.x + threadIdx.x; iBatch < nBatch; iBatch += blockDim.x * gridDim.x) {
        // get fields for this batch index
        float fields[nFields] = {0.0};
        for (int iField = 0; iField < nIndices; iField++) {
            fields[indices[iField]] = phi[iBatch*nIndices+iField];
        }

        output[iBatch] = Model::V(parameters, fields);
    }
}

// Define the GPU implementation that launches the CUDA kernel.
template <typename Model>
void PotFunctor<GPUDevice, Model>::operator()(
    const GPUDevice& d,
    const float* phi,
    const float* parameters, 
    const int* indices,
    float* output,
    const int nBatch,
    const int nIndices
) {
    int nThreadsPerBlock = N_THREADS_PER_BLOCK;
    int nBlocks = 1 + (nBatch - 1) / nThreadsPerBlock;
    PotCudaKernel<Model> <<<nBlocks, nThreadsPerBlock, 0, d.stream()>>>(
        phi, parameters, indices, output, nBatch, nIndices
    );
}

#endif  // GOOGLE_CUDA

#define REGISTER_MODEL_POT_KERNEL_GPU(MODEL) \
  extern template class PotFunctor<GPUDevice, MODEL>; \
  REGISTER_KERNEL_BUILDER( \
      Name(#MODEL "Potential").Device(DEVICE_GPU), \
      PotKernel<GPUDevice, MODEL>);
