#include "tensorflow/core/framework/op.h"
#include "tensorflow/core/framework/shape_inference.h"

#define REGISTER_MODEL_LOSS_GRAD_OP(MODEL) \
REGISTER_OP(#MODEL "LossGrad") \
.Input("rho: float32") \
.Input("phi: float32") \
.Input("params: float32") \
.Input("indices: int32") \
.Input("false_vacuum: float32") \
.Input("loss_output: float32") \
.Input("loss_sign: int32") \
.Input("hesse: float32") \
.Input("mode: int32") \
.Output("output: float32") \
.SetShapeFn([](tensorflow::shape_inference::InferenceContext* c) { \
    tensorflow::shape_inference::ShapeHandle rho; \
    tensorflow::shape_inference::ShapeHandle phi; \
    tensorflow::shape_inference::ShapeHandle params; \
    tensorflow::shape_inference::ShapeHandle indices; \
    tensorflow::shape_inference::ShapeHandle falseVacuum; \
    tensorflow::shape_inference::ShapeHandle lossOutput; \
    tensorflow::shape_inference::ShapeHandle lossSign; \
    tensorflow::shape_inference::ShapeHandle hesse; \
    tensorflow::shape_inference::ShapeHandle mode; \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(0), 1, &rho)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(1), 2, &phi)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(2), 1, &params)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(3), 1, &indices)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(4), 1, &falseVacuum)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(5), 2, &lossOutput)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(6), 2, &lossSign)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(7), 3, &hesse)); \
    TF_RETURN_IF_ERROR(c->WithRank(c->input(8), 0, &mode)); \
    tensorflow::shape_inference::DimensionHandle unused; \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(phi,1), c->Dim(indices,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(phi,0), c->Dim(rho,0), &unused)); \
    TF_RETURN_IF_ERROR(c->WithValue(c->Dim(params, 0), MODEL::nParameters, &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(falseVacuum,0), c->Dim(indices,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(lossOutput,0), c->Dim(rho,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(lossOutput,1), c->Dim(indices,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(lossSign,0), c->Dim(rho,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(lossSign,1), c->Dim(indices,0), &unused)); \
    TF_RETURN_IF_ERROR(c->Merge(c->Dim(hesse,0), c->Dim(rho,0), &unused)); \
    TF_RETURN_IF_ERROR(c->WithValue(c->Dim(hesse, 1), MODEL::nFields(), &unused)); \
    TF_RETURN_IF_ERROR(c->WithValue(c->Dim(hesse, 2), MODEL::nFields(), &unused)); \
    tensorflow::shape_inference::ShapeHandle output; \
    TF_RETURN_IF_ERROR(c->Concatenate(c->Matrix(c->Dim(rho,0), c->Dim(indices,0)), c->Vector(c->Dim(indices,0)), &output)); \
    c->set_output(0, output); \
    return tensorflow::Status(); \
});
