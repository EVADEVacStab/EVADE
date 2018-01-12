#include "EVADE/Models/ModelDummy.hpp"
#include <iostream>

Polynomial ModelDummy::VPoly(const std::vector<double>&) {
  Polynomial eq1;

  eq1[{ 1, 1 }] = -2.;
  eq1[{ 0, 3 }] = -1.;
  eq1[{ 2, 0 }] = 1.;
  eq1[{ 0, 0 }] = 4.;
  return eq1;
}



std::vector<std::string> ModelDummy::get_varnames() {
  return {
           "x0", "x1"
  };
}



double ModelDummy::V(
    const std::vector<double>&,
    const std::vector<double>&) {
  return -1000.;
}
