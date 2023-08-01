#include <pybind11/pybind11.h>
#include <pybind11/stl.h>


#include "Models/CDN2HDM.hpp"
#include "Models/MSSM.hpp"
#include "Models/MuNuSSM.hpp"
#include "Models/N2HDM.hpp"
#include "Models/NMSSM.hpp"
#include "Models/TRSM.hpp"

namespace py = pybind11;
constexpr auto byref = py::return_value_policy::reference_internal;

PYBIND11_MODULE(evade, m) {
    m.doc() = "This module contains the potentials for the models defined in EVADE.";
 
    py::class_<CDN2HDM>(m, "CDN2HDM")
    .def_readonly_static("parameterNames", &CDN2HDM::parNames)
    .def_readonly_static("fieldNames", &CDN2HDM::fieldNames)
    .def_readonly_static("parameterMassDims", &CDN2HDM::parMassDims)
    .def_static("initialVacuum", &CDN2HDM::InitialVacuum, py::arg("parameters"))
    .def_static("V", &CDN2HDM::V, py::arg("parameters"), py::arg("fields"))
    .def_static("dV", &CDN2HDM::dV, py::arg("parameters"), py::arg("fields"));
    
    py::class_<MSSM>(m, "MSSM")
    .def_readonly_static("parameterNames", &MSSM::parNames)
    .def_readonly_static("fieldNames", &MSSM::fieldNames)
    .def_readonly_static("parameterMassDims", &MSSM::parMassDims)
    .def_static("initialVacuum", &MSSM::InitialVacuum, py::arg("parameters"))
    .def_static("V", &MSSM::V, py::arg("parameters"), py::arg("fields"))
    .def_static("dV", &MSSM::dV, py::arg("parameters"), py::arg("fields"));
    
    py::class_<MuNuSSM>(m, "MuNuSSM")
    .def_readonly_static("parameterNames", &MuNuSSM::parNames)
    .def_readonly_static("fieldNames", &MuNuSSM::fieldNames)
    .def_readonly_static("parameterMassDims", &MuNuSSM::parMassDims)
    .def_static("initialVacuum", &MuNuSSM::InitialVacuum, py::arg("parameters"))
    .def_static("V", &MuNuSSM::V, py::arg("parameters"), py::arg("fields"))
    .def_static("dV", &MuNuSSM::dV, py::arg("parameters"), py::arg("fields"));
    
    py::class_<N2HDM>(m, "N2HDM")
    .def_readonly_static("parameterNames", &N2HDM::parNames)
    .def_readonly_static("fieldNames", &N2HDM::fieldNames)
    .def_readonly_static("parameterMassDims", &N2HDM::parMassDims)
    .def_static("initialVacuum", &N2HDM::InitialVacuum, py::arg("parameters"))
    .def_static("V", &N2HDM::V, py::arg("parameters"), py::arg("fields"))
    .def_static("dV", &N2HDM::dV, py::arg("parameters"), py::arg("fields"));
    
    py::class_<NMSSM>(m, "NMSSM")
    .def_readonly_static("parameterNames", &NMSSM::parNames)
    .def_readonly_static("fieldNames", &NMSSM::fieldNames)
    .def_readonly_static("parameterMassDims", &NMSSM::parMassDims)
    .def_static("initialVacuum", &NMSSM::InitialVacuum, py::arg("parameters"))
    .def_static("V", &NMSSM::V, py::arg("parameters"), py::arg("fields"))
    .def_static("dV", &NMSSM::dV, py::arg("parameters"), py::arg("fields"));
    
    py::class_<TRSM>(m, "TRSM")
    .def_readonly_static("parameterNames", &TRSM::parNames)
    .def_readonly_static("fieldNames", &TRSM::fieldNames)
    .def_readonly_static("parameterMassDims", &TRSM::parMassDims)
    .def_static("initialVacuum", &TRSM::InitialVacuum, py::arg("parameters"))
    .def_static("V", &TRSM::V, py::arg("parameters"), py::arg("fields"))
    .def_static("dV", &TRSM::dV, py::arg("parameters"), py::arg("fields"));

}
