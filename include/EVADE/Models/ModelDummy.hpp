#ifndef MODELS_MODELDUMMY_H
#define MODELS_MODELDUMMY_H

/** @file */
#include <vector>

#include "EVADE/Polynomial.hpp"

class ModelDummy {
public:

  /**
   * Get the names of the fields for this model.
   * @return vector of fieldnames
   */
  static std::vector<std::string> Fieldnames();

  /**
   * Get the potential for given parameters.
   * @param  parameters the model parameters
   * @return            the potential as a polynomial
   */
  static Polynomial VPoly(const std::vector<double>& parameters);

  /**
   * Get the value of the potential at a fieldspace point.
   * @param  parameters the model parameters
   * @param  fields     the field values
   * @return            the potential value
   */
  static double V(const std::vector<double>& parameters,
                  const std::vector<double>& fields);
};

#endif
