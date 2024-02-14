#ifndef POT_GRAD_KERNEL_H_
#define POT_GRAD_KERNEL_H_

#include <unsupported/Eigen/CXX11/Tensor>
#include "tensorflow/core/framework/op_kernel.h"

#include "constants.hpp"

using namespace tensorflow;
using CPUDevice = Eigen::ThreadPoolDevice;
using GPUDevice = Eigen::GpuDevice;

template <typename Device, typename Model>
struct PotGradFunctor {
  void operator()(
    const Device& d, 
    const float* phi, 
    const float* parameters, 
    const int* indices,
    float* output,
    const int nBatch,
    const int nIndices
  );
};

#if GOOGLE_CUDA
template <typename Model>
struct PotGradFunctor<GPUDevice, Model> {
  void operator()(
    const GPUDevice& d, 
    const float* phi, 
    const float* parameters, 
    const int* indices, 
    float* output,
    const int nBatch,
    const int nIndices
  );
};
#endif

template <typename Device, typename Model>
class PotGradKernel : public OpKernel {
 public:
  explicit PotGradKernel(OpKernelConstruction* context) : OpKernel(context) {}

  void Compute(OpKernelContext* context) override {
    const Tensor& phiTensor = context->input(0);
    const Tensor& paramTensor = context->input(1);
    const Tensor& indicesTensor = context->input(2);

    constexpr int nParameters = Model::nParameters;
    constexpr int nFields = Model::nFields();

    // check ranks
    OP_REQUIRES(
      context, 
      phiTensor.dims() == 2 &&
      paramTensor.dims() == 1 && 
      indicesTensor.dims() == 1,
      errors::InvalidArgument("Invalid tensor rank")
    );
    // check sizes
    OP_REQUIRES(
      context, 
      phiTensor.dim_size(1) == indicesTensor.dim_size(0) &&
      paramTensor.dim_size(0) == nParameters,
      errors::InvalidArgument("Invalid tensor length")
    );

    const int nBatch = static_cast<int>(phiTensor.dim_size(0));
    const int nIndices = static_cast<int>(indicesTensor.NumElements());
    OP_REQUIRES(context, nIndices >= 1, errors::InvalidArgument("Need at least 1 index"));
    OP_REQUIRES(context, nIndices <= nFields, errors::InvalidArgument("More indices than fields"));

    Tensor* outputTensor = NULL;
    OP_REQUIRES_OK(context, context->allocate_output(0, TensorShape({nBatch, nIndices}), &outputTensor));
    auto output = outputTensor->flat<float>().data();

    auto phi = phiTensor.flat<float>().data();
    auto parameters = paramTensor.flat<float>().data();
    auto indices = indicesTensor.flat<int>().data();

    PotGradFunctor<Device, Model>()(
        context->eigen_device<Device>(),
        phi,
        parameters,
        indices,
        output,
        nBatch,
        nIndices
    );
  }
};

#endif
