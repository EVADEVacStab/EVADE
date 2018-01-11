#ifndef MODELS_MODELDUMMY_H
#define MODELS_MODELDUMMY_H

#include "EVADE/Polynomial.hpp"

class ModelDummy {
public:
  static std::vector<Polynomial> StatCondsForFields(
    const std::vector<double>&      parameters,
    const std::vector<std::string>& nonZeroFields);

  static std::vector<std::string> get_varnames();

  static double V(const std::vector<double>& parameters,
                  const std::vector<double>& fields);
};

#endif
