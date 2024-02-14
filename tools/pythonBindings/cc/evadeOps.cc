// ops
#include "./ops/loss_op.hpp"
#include "./ops/loss_grad_op.hpp"
#include "./ops/pot_op.hpp"
#include "./ops/pot_grad_op.hpp"
// cpu kernels
#include "./kernels/cpu/loss_kernel_cpu.hpp"
#include "./kernels/cpu/loss_grad_kernel_cpu.hpp"
#include "./kernels/cpu/pot_kernel_cpu.hpp"
#include "./kernels/cpu/pot_grad_kernel_cpu.hpp"
// gpu kernels
#include "./kernels/gpu/loss_kernel_gpu.hpp"
#include "./kernels/gpu/loss_grad_kernel_gpu.hpp"
#include "./kernels/gpu/pot_kernel_gpu.hpp"
#include "./kernels/gpu/pot_grad_kernel_gpu.hpp"

#ifndef SHOULD_REGISTER_GPU
#define REGISTER(MODEL) \
REGISTER_MODEL_LOSS_OP(MODEL) \
REGISTER_MODEL_LOSS_GRAD_OP(MODEL) \
REGISTER_MODEL_POT_OP(MODEL) \
REGISTER_MODEL_POT_GRAD_OP(MODEL) \
REGISTER_MODEL_LOSS_KERNEL_CPU(MODEL) \
REGISTER_MODEL_LOSS_GRAD_KERNEL_CPU(MODEL) \
REGISTER_MODEL_POT_KERNEL_CPU(MODEL) \
REGISTER_MODEL_POT_GRAD_KERNEL_CPU(MODEL) \
REGISTER_MODEL_LOSS_KERNEL_CPU_XLA(MODEL) \
REGISTER_MODEL_LOSS_GRAD_KERNEL_CPU_XLA(MODEL)
#else
#define REGISTER(MODEL) \
REGISTER_MODEL_LOSS_OP(MODEL) \
REGISTER_MODEL_LOSS_GRAD_OP(MODEL) \
REGISTER_MODEL_POT_OP(MODEL) \
REGISTER_MODEL_POT_GRAD_OP(MODEL) \
REGISTER_MODEL_LOSS_KERNEL_GPU(MODEL) \
REGISTER_MODEL_LOSS_GRAD_KERNEL_GPU(MODEL) \
REGISTER_MODEL_POT_KERNEL_GPU(MODEL) \
REGISTER_MODEL_POT_GRAD_KERNEL_GPU(MODEL) \
REGISTER_MODEL_LOSS_KERNEL_GPU_XLA_OP(MODEL) \
REGISTER_MODEL_LOSS_GRAD_KERNEL_GPU_XLA_OP(MODEL)
#endif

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