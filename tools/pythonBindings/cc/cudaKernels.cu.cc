#ifdef GOOGLE_CUDA
#include "kernels/gpu/loss_kernel_gpu.hpp"
#include "kernels/gpu/loss_grad_kernel_gpu.hpp"
#include "kernels/gpu/pot_kernel_gpu.hpp"
#include "kernels/gpu/pot_grad_kernel_gpu.hpp"

#define REGISTER(MODEL) \
template struct LossFunctor<GPUDevice, MODEL>; \
template struct LossGradFunctor<GPUDevice, MODEL>; \
template struct PotFunctor<GPUDevice, MODEL>; \
template struct PotGradFunctor<GPUDevice, MODEL>; \
REGISTER_MODEL_LOSS_KERNEL_GPU_XLA_TARGET(MODEL) \
REGISTER_MODEL_LOSS_GRAD_KERNEL_GPU_XLA_TARGET(MODEL)

#include "./modelFiles/MSSM.hpp"
REGISTER(MSSM)

#include "./modelFiles/NMSSM.hpp"
REGISTER(NMSSM)

#include "./modelFiles/N2HDM.hpp"
REGISTER(N2HDM)

#include "./modelFiles/TRSM.hpp"
REGISTER(TRSM)

#include "./modelFiles/MuNuSSM.hpp"
REGISTER(MuNuSSM)

#include "./modelFiles/CDN2HDM.hpp"
REGISTER(CDN2HDM)

#endif // GOOGLE_CUDA