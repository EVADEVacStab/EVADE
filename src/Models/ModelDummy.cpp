#include "EVADE/Models/ModelDummy.hpp"
#include <iostream>


/////////////////////// Static member functions ///////////////////////////

Polynomial ModelDummy::VPoly(const std::vector<double>&) {
  Polynomial eq1;

  eq1[{ 1, 1 }] = -2.;
  eq1[{ 0, 3 }] = -1.;
  eq1[{ 2, 0 }] = 1.;
  eq1[{ 0, 0 }] = 4.;
  return eq1;
}



const std::vector<std::string>& ModelDummy::FieldNames() {
  static const std::vector<std::string> fieldNames {
    "x0", "x1"
  };

  return fieldNames;
}



const std::vector<std::string>& ModelDummy::ParameterNames() {
  static const std::vector<std::string> parNames{
    "p1", "p2"
  };

  return parNames;
}



double ModelDummy::V(
    const std::vector<double>&,
    const std::vector<double>&) {
  return -1000.;
}



std::vector<double> ModelDummy::InitialVacuum(const std::vector<double>&) {
  return {
           1., 2.
  };
}



////////////////////// Non-Static member functions ////////////////////////

ModelDummy::ModelDummy(const std::vector<double>& parameters) : p_{parameters} {}


double ModelDummy::Msq(const std::vector<double>&) const {
  return 10.;
}



double ModelDummy::A(const std::vector<double>&) const {
  return 1.;
}



double ModelDummy::Lam(const std::vector<double>&) const {
  return 0.01;
}
