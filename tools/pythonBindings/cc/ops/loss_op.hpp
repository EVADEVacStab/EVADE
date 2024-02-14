#include "tensorflow/core/framework/op.h"
#include "tensorflow/core/framework/shape_inference.h"

#define REGISTER_MODEL_LOSS_OP(MODEL) \
REGISTER_OP(#MODEL "Loss") \
.Input("rho: float32") \
.Input("phi: float32") \
.Input("params: float32") \
.Input("indices: int32") \
.Input("false_vacuum: float32") \
.Input("mode: int32") \
.Output("output: float32") \
.Output("output_sign: int32") \
.Output("hesse_output: float32") \
.SetShapeFn([](tensorflow::shape_inference::InferenceContext* c) { \
    tensorflow::shape_inference::ShapeHandle rho; \
    tensorflow::shape_inference::ShapeHandle phi; \
    tensorflow::shape_inference::ShapeHandle params; \
    tensorflow::shape_inference::ShapeHandle indices; \
    tensorflow::shape_inference::ShapeHandle falseVacuum; \
    tensorflow::shape_inference::ShapeHandle mode; \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(0), 1, &rho)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(1), 2, &phi)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(2), 1, &params)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(3), 1, &indices)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(4), 1, &falseVacuum)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(5), 0, &mode)); \
    tensorflow::shape_inference::DimensionHandle unused; \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(phi,1), c->Dim(indices,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(phi,0), c->Dim(rho,0), &unused)); \
    TF_RETURN_IF_ERROR(c->WithValue(c->Dim(params, 0), MODEL::nParameters, &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(falseVacuum,0), c->Dim(indices,0), &unused)); \
    c->set_output(0, c->Matrix(c->Dim(rho,0), c->Dim(indices,0))); \
    c->set_output(1, c->Matrix(c->Dim(rho,0), c->Dim(indices,0))); \
    tensorflow::shape_inference::ShapeHandle hesseOutput; \
    TF_RETURN_IF_ERROR(c->Concatenate(c->Matrix(c->Dim(rho,0), MODEL::nFields()), c->Vector(MODEL::nFields()), &hesseOutput)); \
    c->set_output(2, hesseOutput); \
  return tensorflow::Status(); \
});
