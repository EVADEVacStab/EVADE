#ifndef STATIONARITYCONDITIONS_H
#define STATIONARITYCONDITIONS_H

#include <memory>
#include <string>
#include <set>
#include <vector>

#include "Polynomial.hpp"

class ScalingGeneric;
class SolverHom4ps2;
class FieldConfiguration;

template<class Model, class ScalingPolicy = ScalingGeneric, class SolverPolicy = SolverHom4ps2>
class StationarityConditions {
  ScalingPolicy scaling_;
  SolverPolicy solver_;

public:

  explicit StationarityConditions(const SolverPolicy& solver) : scaling_{}, solver_{solver} {}

  explicit StationarityConditions(SolverPolicy&& solver) : scaling_{}, solver_{std::move(solver)} {}

  std::set<FieldConfiguration> SolveForFields(
      const std::vector<double>&      parameters,
      const std::vector<std::string>& nonZeroFields) {
    std::vector<Polynomial> statConds = Model::StatCondsForFields(parameters, nonZeroFields);
    scaling_.ScaleSystem(statConds);
    std::vector<FieldConfiguration> result;
    for (std::vector<double> && x : solver_.Call(statConds, Model::get_varnames())) {
      result.emplace(x, Model::V(parameters, x));
    }
    return result;
  }
};

#endif
