#ifndef LOSS_KERNEL_H_
#define LOSS_KERNEL_H_

#include <unsupported/Eigen/CXX11/Tensor>
#include "tensorflow/core/framework/op_kernel.h"

#include "tensorflow/compiler/xla/service/custom_call_target_registry.h"

#include "constants.hpp"

using namespace tensorflow;
using CPUDevice = Eigen::ThreadPoolDevice;
using GPUDevice = Eigen::GpuDevice;

template <typename Device, typename Model>
struct LossFunctor {
  void operator()(
    const Device& d, 
    const float* rho, 
    const float* phi, 
    const float* parameters, 
    const int* indices,
    const float* falseVacuum,
    const int* mode,
    float* output,
    int* outputSign,
    float* hesseOutput,
    const int nRho,
    const int nIndices
  );
};

#if GOOGLE_CUDA
template <typename Model>
struct LossFunctor<GPUDevice, Model> {
  void operator()(
    const GPUDevice& d, 
    const float* rho, 
    const float* phi, 
    const float* parameters, 
    const int* indices, 
    const float* falseVacuum,
    const int* mode,
    float* output,
    int* outputSign,
    float* hesseOutput,
    const int nRho,
    const int nIndices
  );
};
#endif

template <typename Device, typename Model>
class LossKernel : public OpKernel {
 public:
  explicit LossKernel(OpKernelConstruction* context) : OpKernel(context) {}

  void Compute(OpKernelContext* context) override {
    const Tensor& rhoTensor = context->input(0);
    const Tensor& phiTensor = context->input(1);
    const Tensor& paramTensor = context->input(2);
    const Tensor& indicesTensor = context->input(3);
    const Tensor& falseVacuumTensor = context->input(4);
    const Tensor& modeTensor = context->input(5);

    constexpr int nParameters = Model::nParameters;
    constexpr int nFields = Model::nFields();

    // check ranks
    OP_REQUIRES(
      context, 
      rhoTensor.dims() == 1 && 
      phiTensor.dims() == 2 &&
      paramTensor.dims() == 1 && 
      indicesTensor.dims() == 1 &&
      falseVacuumTensor.dims() == 1 &&
      modeTensor.dims() == 0,
      errors::InvalidArgument("Invalid tensor rank")
    );
    // check sizes
    OP_REQUIRES(
      context, 
      rhoTensor.dim_size(0) == phiTensor.dim_size(0) &&
      phiTensor.dim_size(1) == indicesTensor.dim_size(0) &&
      paramTensor.dim_size(0) == nParameters &&
      falseVacuumTensor.dim_size(0) == indicesTensor.dim_size(0),
      errors::InvalidArgument("Invalid tensor length")
    );

    const int nRho = static_cast<int>(rhoTensor.NumElements());
    const int nIndices = static_cast<int>(indicesTensor.NumElements());
    OP_REQUIRES(context, nRho >= 3, errors::InvalidArgument("Need at least 3 rho values"));
    OP_REQUIRES(context, nIndices >= 1, errors::InvalidArgument("Need at least 1 index"));
    OP_REQUIRES(context, nIndices <= nFields, errors::InvalidArgument("More indices than fields"));

    Tensor* outputTensor = NULL;
    Tensor* outputSignTensor = NULL;
    Tensor* hesseOutputTensor = NULL;
    OP_REQUIRES_OK(context, context->allocate_output(0, TensorShape({nRho, nIndices}), &outputTensor));
    OP_REQUIRES_OK(context, context->allocate_output(1, TensorShape({nRho, nIndices}), &outputSignTensor));
    OP_REQUIRES_OK(context, context->allocate_output(2, TensorShape({nRho, nFields, nFields}), &hesseOutputTensor));
    auto output = outputTensor->flat<float>().data();
    auto outputSign = outputSignTensor->flat<int>().data();
    auto hesseOutput = hesseOutputTensor->flat<float>().data();

    auto rho = rhoTensor.flat<float>().data();
    auto phi = phiTensor.flat<float>().data();
    auto parameters = paramTensor.flat<float>().data();
    auto indices = indicesTensor.flat<int>().data();
    auto falseVacuum = falseVacuumTensor.flat<float>().data();
    auto mode = modeTensor.flat<int>().data();

    LossFunctor<Device, Model>()(
        context->eigen_device<Device>(),
        rho,
        phi,
        parameters,
        indices,
        falseVacuum,
        mode,
        output,
        outputSign,
        hesseOutput,
        nRho,
        nIndices
    );
  }
};

#endif
