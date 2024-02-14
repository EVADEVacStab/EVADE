#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "pybindModelFiles/CDN2HDM.hpp"
#include "pybindModelFiles/MSSM.hpp"
#include "pybindModelFiles/MuNuSSM.hpp"
#include "pybindModelFiles/N2HDM.hpp"
#include "pybindModelFiles/NMSSM.hpp"
#include "pybindModelFiles/TRSM.hpp"

#define CREATE_BINDING(MODEL) \
py::class_<MODEL>(m, #MODEL) \
.def_readonly_static("parameterNames", &MODEL::parameterNames) \
.def_readonly_static("fieldNames", &MODEL::fieldNames) \
.def_readonly_static("parameterMassDims", &MODEL::parMassDims) \
.def_static("initialVacuum", &MODEL::initialVacuum, py::arg("parameters")) \
.def_static("V", &MODEL::V, py::arg("parameters"), py::arg("fields")) \
.def_static("dV", &MODEL::dV, py::arg("parameters"), py::arg("fields")) \
.def_static("Vhess", &MODEL::Vhess, py::arg("parameters"), py::arg("fields"));

namespace py = pybind11;
constexpr auto byref = py::return_value_policy::reference_internal;

PYBIND11_MODULE(_modelBindings, m) {
    
    CREATE_BINDING(CDN2HDM);
    CREATE_BINDING(MSSM);
    CREATE_BINDING(MuNuSSM);
    CREATE_BINDING(N2HDM);
    CREATE_BINDING(NMSSM);
    CREATE_BINDING(TRSM);

}
