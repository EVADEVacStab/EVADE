#ifndef SCALINGPOLICIES_GENERICSCALING_H
#define SCALINGPOLICIES_GENERICSCALING_H

#include <vector>
#include "src/Polynomial.hpp"



class GenericScaling {
  std::vector<double> varscale_;
public:
  GenericScaling();
  void ScaleSystem(std::vector<Polynomial>& equations);
  void UnscaleSolutions(std::vector<std::vector<double> >& solutions);
};

#endif
