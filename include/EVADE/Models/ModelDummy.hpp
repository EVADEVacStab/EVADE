#ifndef MODELS_MODELDUMMY_H
#define MODELS_MODELDUMMY_H

#include <vector>

#include "EVADE/Polynomial.hpp"

class ModelDummy {
public:
  static std::vector<std::string> get_varnames();

  static Polynomial VPoly(const std::vector<double>& parameters);

  static double V(const std::vector<double>& parameters,
                  const std::vector<double>& fields);
};

#endif
