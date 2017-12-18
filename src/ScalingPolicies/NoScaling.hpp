#ifndef SCALINGPOLICIES_NOSCALING_H
#define SCALINGPOLICIES_NOSCALING_H

#include <vector>

#include "src/Polynomial.hpp"

class NoScaling {
public:
  void ScaleSystem(std::vector<Polynomial>& equations);
  void UnscaleSolutions(std::vector<std::vector<double> >& solutions);
};

#endif
