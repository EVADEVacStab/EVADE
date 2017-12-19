#ifndef TUNNELINGCALCULATOR_H
#define TUNNELINGCALCULATOR_H

#include "FieldspacePoint.hpp"
#include "Utilities.hpp"

std::vector<double> ToDirection(const FieldspacePoint& from,
                                const FieldspacePoint& to);

template<class ModelParam, class TunnelingPolicy>
class TunnelingCalculator {
  const ModelParam model_;

public:
  TunnelingCalculator(const std::vector<double>& parameters) : model_{parameters}
  {}

  double operator()(const FieldspacePoint& to) {
    std::vector<double> direction = ToDirection(model_.GetInitialVacuum(), to);

    return TunnelingPolicy::CalculateTunneling(direction, model_);
  }
};



#endif
