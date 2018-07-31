#pragma once
/** @file */
#include <cstddef>
#include <string>
#include <vector>

#include "EVADE/FieldspacePoint.hpp"
#include "EVADE/Utilities/Polynomial.hpp"

namespace EVADE {

namespace Scaling {
class Generic;
}
namespace Solver {
class Hom4ps2;
}

namespace Detail {
/**
 * Looks for the target strings in the source vector and returns a list of
 * indices they can be found at.
 * @param  targets the target strings to look for
 * @param  source  the vector of strings the returned indices refer to
 * @return         the indices i such that source[i] is in target
 */
std::vector<size_t>
PositionsOfElementsIn(const std::vector<std::string> &targets,
                      const std::vector<std::string> &source);
} // namespace Detail

/**
 * Template class to solve the stationarity conditions of a model.
 * @tparam Model the current model, only static member functions are used
 * @tparam ScalingPolicy the ScalingPolicy to use, public base class
 * @tparam SolverPolicy the solver to use, public base class
 */
template <class Model, class ScalingPolicy = Scaling::Generic,
          class SolverPolicy = Solver::Hom4ps2>
class StationarityConditions : public ScalingPolicy, public SolverPolicy {
public:
  /**
   * Default constructor.
   * Requires Scaling and Solver Policies to be default-constructible.
   */
  explicit StationarityConditions() : ScalingPolicy{}, SolverPolicy{} {}

  /**
   * Constructor from manually created scaler.
   * Requires ScalingPolicy to be copy-constructible and SolverPolicy to be
   * default-constructible.
   * @param  scaler customized ScalingPolicy object
   */
  explicit StationarityConditions(ScalingPolicy &&scaler)
      : ScalingPolicy{std::move(scaler)}, SolverPolicy{} {}

  /**
   * Constructor from manually created solver.
   * Requires ScalingPolicy to be default-constructible and SolverPolicy to be
   * copy-constructible.
   * @param  solver customized ScalingPolicy object
   */
  explicit StationarityConditions(SolverPolicy &&solver)
      : ScalingPolicy{}, SolverPolicy{std::move(solver)} {}

  /**
   * Constructor from manually created scaler and solver.
   * Requires ScalingPolicy and SolverPolicy to be copy-constructible.
   * @param  scaler customized ScalingPolicy object
   * @param  solver customized ScalingPolicy object
   */
  explicit StationarityConditions(const ScalingPolicy &scaler,
                                  const SolverPolicy &solver)
      : ScalingPolicy{scaler}, SolverPolicy{solver} {}

  /**
   * Solve the stationarity conditions for given parameters and a set of fields
   * to consider.
   * @param  parameters    parameter point, passed to the model member functions
   * @param  nonZeroFields names of the fields to consider, passed to
   * Model::StatCondsForFields
   * @return               a vector of FieldspacePoint instances containing the
   * real solutions of the stationarity conditions
   */
  std::vector<FieldspacePoint>
  SolveForFields(const std::vector<double> &parameters,
                 const std::vector<std::string> &nonZeroFields) {
    auto statConds = Utilities::DivergenceForNonZero(
        Model::VPoly(parameters),
        Detail::PositionsOfElementsIn(nonZeroFields, Model::FieldNames()));

    std::vector<std::string> reducedFieldNames;
    for (size_t i :
         Detail::PositionsOfElementsIn(nonZeroFields, Model::FieldNames())) {
      reducedFieldNames.emplace_back(Model::FieldNames()[i]);
    }

    ScalingPolicy::ScaleSystem(statConds);
    auto solutions = SolverPolicy::Call(statConds, reducedFieldNames);
    ScalingPolicy::UnscaleSolutions(solutions);
    for (auto &x : solutions) {
      ReinsertZeroFields(
          x, Detail::PositionsOfElementsIn(nonZeroFields, Model::FieldNames()),
          Model::FieldNames().size());
    }

    std::vector<FieldspacePoint> result;
    for (const auto &x : solutions) {
      result.emplace_back(x, Model::V(parameters, x));
    }
    return result;
  }
};
} // namespace EVADE
