#include "EVADE/Models/ModelDummy.hpp"

std::vector<Polynomial> ModelDummy::StatCondsForFields(
    const std::vector<double>&,
    const std::vector<std::string>&) {
  Polynomial eq1;

  eq1[{ 2, 0 }] = 1.;
  eq1[{ 1, 1 }] = -2.;
  eq1[{ 0, 2 }] = -1.;
  eq1[{ 0, 0 }] = 4.;

  Polynomial eq2;

  eq2[{ 2, 0 }] = 1.;
  eq2[{ 1, 1 }] = -3.;
  eq2[{ 0, 2 }] = 2.;

  return {
           eq1, eq2
  };
}



std::vector<std::string> ModelDummy::get_varnames() {
  return {
           "x1", "x2"
  };
}



double ModelDummy::V(
    const std::vector<double>&,
    const std::vector<double>&) {
  return -1000.;
}
