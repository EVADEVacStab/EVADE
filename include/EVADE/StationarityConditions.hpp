#ifndef STATIONARITYCONDITIONS_H
#define STATIONARITYCONDITIONS_H
/** @file */
#include <string>
#include <set>
#include <vector>

#include "FieldspacePoint.hpp"
#include "Polynomial.hpp"

class ScalingGeneric;
class SolverHom4ps2;

#include <iostream>

/** @relates StationarityConditions
 * Checks which of the fields are set to zero.
 * @param  nonZeroFields names of the non-zero fields
 * @param  allFields     names of all fields
 * @return               the ith element is true if and only if allFields[i] does not appear in nonZeroFields
 */
std::vector<bool> WhichFieldsAreZero(const std::vector<std::string>& nonZeroFields,
                                     const std::vector<std::string>& allFields);

/**
 * Template class to solve the stationarity conditions of a model.
 * @tparam Model the current model, only static member functions are used
 * @tparam ScalingPolicy the ScalingPolicy to use, public base class
 * @tparam SolverPolicy the solver to use, public base class
 */
template<class Model, class ScalingPolicy = ScalingGeneric, class SolverPolicy = SolverHom4ps2>
class StationarityConditions : public ScalingPolicy, public SolverPolicy {
public:

  /**
   * Default constructor.
   * Requires Scaling and Solver Policies to be default-constructible.
   */
  explicit StationarityConditions() : ScalingPolicy{}, SolverPolicy{} {}

  /**
   * Constructor from manually created scaler.
   * Requires ScalingPolicy to be copy-constructible and SolverPolicy to be default-constructible.
   * @param  scaler customized ScalingPolicy object
   */
  explicit StationarityConditions(const ScalingPolicy& scaler) : ScalingPolicy{scaler}, SolverPolicy{} {}

  /**
   * Constructor from manually created solver.
   * Requires ScalingPolicy to be default-constructible and SolverPolicy to be copy-constructible.
   * @param  solver customized ScalingPolicy object
   */
  explicit StationarityConditions(const SolverPolicy& solver) : ScalingPolicy{}, SolverPolicy{solver} {}

  /**
   * Constructor from manually created scaler and solver.
   * Requires ScalingPolicy and SolverPolicy to be copy-constructible.
   * @param  scaler customized ScalingPolicy object
   * @param  solver customized ScalingPolicy object
   */
  explicit StationarityConditions(
    const ScalingPolicy& scaler,
    const SolverPolicy&  solver) : ScalingPolicy{scaler}, SolverPolicy{solver} {}

  /**
   * Solve the stationarity conditions for given parameters and a set of fields to consider.
   * @param  parameters    parameter point, passed to the model member functions
   * @param  nonZeroFields names of the fields to consider, passed to Model::StatCondsForFields
   * @return               a set of FieldspacePoint instances containing the real solutions of the stationarity conditions unique and ordered
   */
  std::set<FieldspacePoint> SolveForFields(
      const std::vector<double>&      parameters,
      const std::vector<std::string>& nonZeroFields) {
    auto statConds = DivergenceForNonZero(
      Model::VPoly(parameters),
      WhichFieldsAreZero(nonZeroFields, Model::get_varnames())
      );

    ScalingPolicy::ScaleSystem(statConds);
    auto solutions = SolverPolicy::Call(statConds, Model::get_varnames());
    ScalingPolicy::UnscaleSolutions(solutions);
    std::set<FieldspacePoint> result;
    for (const auto& x : solutions) {
      result.emplace(x, Model::V(parameters, x));
    }
    return result;
  }
};

#endif
