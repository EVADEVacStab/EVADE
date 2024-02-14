#ifndef LOSS_GRAD_KERNEL_H_
#define LOSS_GRAD_KERNEL_H_

#include <unsupported/Eigen/CXX11/Tensor>
#include "tensorflow/core/framework/op_kernel.h"

#include "tensorflow/compiler/xla/service/custom_call_target_registry.h"

#include "constants.hpp"

using namespace tensorflow;
using CPUDevice = Eigen::ThreadPoolDevice;
using GPUDevice = Eigen::GpuDevice;

template <typename Device, typename Model>
struct LossGradFunctor {
  void operator()(
    const Device& d, 
    const float* rho, 
    const float* phi,
    const float* parameters, 
    const int* indices, 
    const float* falseVacuum,
    const float* lossOutput,
    const int* lossOutputSign,
    const float* hesse,
    const int* mode,
    float* output,
    const int nRho,
    const int nIndices
  );
};

#if GOOGLE_CUDA
template <typename Model>
struct LossGradFunctor<GPUDevice, Model> {
  void operator()(
    const GPUDevice& d, 
    const float* rho, 
    const float* phi, 
    const float* parameters, 
    const int* indices, 
    const float* falseVacuum,
    const float* lossOutput,
    const int* lossOutputSign,
    const float* hesse,
    const int* mode,
    float* output,
    const int nRho,
    const int nIndices
  );
};
#endif

template <typename Device, typename Model>
class LossGradKernel : public OpKernel {
 public:
  explicit LossGradKernel(OpKernelConstruction* context) : OpKernel(context) {}

  void Compute(OpKernelContext* context) override {
    const Tensor& rhoTensor = context->input(0);
    const Tensor& phiTensor = context->input(1);
    const Tensor& paramTensor = context->input(2);
    const Tensor& indicesTensor = context->input(3);
    const Tensor& falseVacuumTensor = context->input(4);
    const Tensor& lossOutputTensor = context->input(5);
    const Tensor& lossOutputSignTensor = context->input(6);
    const Tensor& hesseTensor = context->input(7);
    const Tensor& modeTensor = context->input(8);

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
      lossOutputTensor.dims() == 2 &&
      lossOutputSignTensor.dims() == 2 &&
      hesseTensor.dims() == 3 &&
      modeTensor.dims() == 0,
      errors::InvalidArgument("Invalid tensor rank")
    );
    // check sizes
    OP_REQUIRES(
      context, 
      rhoTensor.dim_size(0) == phiTensor.dim_size(0) &&
      phiTensor.dim_size(1) == indicesTensor.dim_size(0) &&
      paramTensor.dim_size(0) == nParameters &&
      falseVacuumTensor.dim_size(0) == indicesTensor.dim_size(0) &&
      lossOutputTensor.dim_size(0) == rhoTensor.dim_size(0) &&
      lossOutputTensor.dim_size(1) == indicesTensor.dim_size(0) && 
      lossOutputSignTensor.dim_size(0) == rhoTensor.dim_size(0) &&
      lossOutputSignTensor.dim_size(1) == indicesTensor.dim_size(0) && 
      hesseTensor.dim_size(0) == rhoTensor.dim_size(0) &&
      hesseTensor.dim_size(1) == nFields &&
      hesseTensor.dim_size(2) == nFields,
      errors::InvalidArgument("Invalid tensor length")
    );

    const int nRho = static_cast<int>(rhoTensor.NumElements());
    const int nIndices = static_cast<int>(indicesTensor.NumElements());
    OP_REQUIRES(context, nRho >= 3, errors::InvalidArgument("Need at least 3 rho values"));
    OP_REQUIRES(context, nIndices >= 1, errors::InvalidArgument("Need at least 1 index"));
    OP_REQUIRES(context, nIndices <= nFields, errors::InvalidArgument("More indices than fields"));


    Tensor* output_tensor = NULL;
    OP_REQUIRES_OK(context, context->allocate_output(0, TensorShape({nRho, nIndices, nIndices}), &output_tensor));
    auto output = output_tensor->flat<float>().data();

    auto rho = rhoTensor.flat<float>().data();
    auto phi = phiTensor.flat<float>().data();
    auto parameters = paramTensor.flat<float>().data();
    auto indices = indicesTensor.flat<int>().data();
    auto falseVacuum = falseVacuumTensor.flat<float>().data();
    auto lossOutput = lossOutputTensor.flat<float>().data();
    auto lossOutputSign = lossOutputSignTensor.flat<int>().data();
    auto hesse = hesseTensor.flat<float>().data();
    auto mode = modeTensor.flat<int>().data();

    LossGradFunctor<Device, Model>()(
        context->eigen_device<Device>(),
        rho,
        phi,
        parameters,
        indices,
        falseVacuum,
        lossOutput,
        lossOutputSign,
        hesse,
        mode,
        output,
        nRho,
        nIndices
    );
  }
};

#endif
