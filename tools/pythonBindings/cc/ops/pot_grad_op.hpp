#include "tensorflow/core/framework/op.h"
#include "tensorflow/core/framework/shape_inference.h"

#define REGISTER_MODEL_POT_GRAD_OP(MODEL) \
REGISTER_OP(#MODEL "PotentialGrad") \
.Input("phi: float32") \
.Input("params: float32") \
.Input("indices: int32") \
.Output("output: float32") \
.SetShapeFn([](tensorflow::shape_inference::InferenceContext* c) { \
    tensorflow::shape_inference::ShapeHandle phi; \
    tensorflow::shape_inference::ShapeHandle params; \
    tensorflow::shape_inference::ShapeHandle indices; \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(0), 2, &phi)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(1), 1, &params)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(2), 1, &indices)); \
    tensorflow::shape_inference::DimensionHandle unused; \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(phi,1), c->Dim(indices,0), &unused)); \
    TF_RETURN_IF_ERROR(c->WithValue(c->Dim(params, 0), MODEL::nParameters, &unused)); \
    c->set_output(0, c->Matrix(c->Dim(phi,0), c->Dim(indices,0))); \
  return tensorflow::Status(); \
});
