#ifndef STATIONARITYCONDITIONS_H
#define STATIONARITYCONDITIONS_H

#include <memory>
#include <string>
#include <set>
#include <vector>

#include "FieldspacePoint.hpp"
#include "Polynomial.hpp"

class ScalingGeneric;
class SolverHom4ps2;

template<class Model, class ScalingPolicy = ScalingGeneric, class SolverPolicy = SolverHom4ps2>
class StationarityConditions : public ScalingPolicy, public SolverPolicy {
public:

  explicit StationarityConditions() : ScalingPolicy{}, SolverPolicy{} {}

  explicit StationarityConditions(const SolverPolicy& solver) : ScalingPolicy{}, SolverPolicy{solver} {}

  explicit StationarityConditions(SolverPolicy&& solver) : ScalingPolicy{}, SolverPolicy{std::move(solver)} {}

  std::set<FieldspacePoint> SolveForFields(
      const std::vector<double>&      parameters,
      const std::vector<std::string>& nonZeroFields) {
    auto statConds = Model::StatCondsForFields(parameters, nonZeroFields);

    ScalingPolicy::ScaleSystem(statConds);
    auto solutions = SolverPolicy::Call(statConds, Model::get_varnames());
    ScalingPolicy::UnscaleSolutions(solutions);
    std::set<FieldspacePoint> result;
    for (const std::vector<double>& x : solutions) {
      result.emplace(x, Model::V(parameters, x));
    }
    return result;
  }
};

#endif
