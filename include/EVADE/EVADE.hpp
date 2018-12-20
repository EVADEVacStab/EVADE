#pragma once
/** @file
 * This header includes the other EVADE headers for the recommended settings.
 * You only need to manually include a header from `EVADE/Models/` for the
 * model you want to study.
 *
 * Using the convenience functions in this header a minimal use would be:
 * ```
 * #include "EVADE/EVADE.hpp"
 * #include "EVADE/Models/YourModel.hpp"
 *
 * void RunEVADE(const std::vector<std::vector<double>> &fieldSets,
 *               const std::vector<std::vector<double>> &parameterPoints) {
 *    using Model = EVADE::Models::YourModel;
 *    StationarityConditions<Model> statConds;
 *    // now loop over the parameter points
 *    for(const auto &parameters : parameterPoints) {
 *      auto result = SolveForFieldSets(statConds, parameters,
 *                                      fieldSets);
 *      CalculateTunneling<Model>(result, parameters);
 *      if( CheckStability(result[0]))
 *        std::cout<<result[0];
 *    }
 * }
 * ```
 * The user only has to supply the fieldSets and the parameterPoints.
 * See the documentation of EVADE::FieldspacePoint for more information on what
 * data they contain and how to get at it.
 *
 */

#include "EVADE/BouncePolicies/Quartic.hpp"
#include "EVADE/FieldspacePoint.hpp"
#include "EVADE/OptimizationPolicices/Unoptimized.hpp"
#include "EVADE/ScalingPolicies/Generic.hpp"
#include "EVADE/SolverPolicies/Hom4ps2.hpp"
#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnellingCalculator.hpp"

#include <algorithm>

namespace EVADE {

/**
 * Function to solve stationarity conditions form multiple field sets.
 * @tparam Model     EVADE model to use. Deduced from the statConds argument.
 * @param statConds  StationarityConditions instance.
 * Default constructed works fine. Note that construction of this is costly and
 * the instance is reusable for different parameter points.
 * @param parameters model parameters
 * @param fieldSets  the field sets as lists of the Model's field names
 * @returns          a sorted vector of unique stationary points
 */
template <class Model>
std::vector<FieldspacePoint>
SolveForFieldSets(StationarityConditions<Model> &statConds,
                  const std::vector<double> &parameters,
                  const std::vector<std::vector<std::string>> &fieldSets) {
  std::vector<FieldspacePoint> result;
  for (const auto &fieldSet : fieldSets) {
    auto tempRes = statConds.SolveForFields(parameters, fieldSet);
    result.insert(result.end(), tempRes.begin(), tempRes.end());
  }
  std::sort(result.begin(), result.end());
  result.erase(std::unique(result.begin(), result.end()), result.end());
  return result;
}

/**
 * Function to calculate the bounce actions for the given stationary points.
 * @tparam Model     EVADE model to use. Has to be specified on call.
 * @param stationaryPoints  FieldspacePoint instances to consider.
 * The calculated bounce action is added and they are sorted from least to most
 * stable.
 * @param parameters        model parameters
 */
template <class Model>
void CalculateTunneling(std::vector<FieldspacePoint> &stationaryPoints,
                        const std::vector<double> &parameters) {
  TunnellingCalculator<Model> tunnel{parameters};
  for (auto &x : stationaryPoints) {
    tunnel.CalculateBounce(x);
  }
  std::sort(stationaryPoints.begin(), stationaryPoints.end());
}

/**
 * Which bound on the bounce action to use to judge the stability of a parameter
 * point.
 * The different cuts reflect the uncertainty from the unknown prefactor when
 * converting the bounce action to a lifetime as well as the uncertainties from
 * approximations int he boucne calculation.
 */
enum class StabilityConstraint {
  strict = 430,  //!< Unstable if B < 430, conservative constraint
  generous = 380 //!< Unstable if B < 380, only exclude if certainly unstable
};

/**
 * Check the stability of tunneling to the given point in fieldspace. Treats all
 * BounceCode values as stable.
 * @param targetPoint the point in fieldspace to tunnel to
 * @param constraint  the bound to use to judge the stability
 */
inline bool
CheckStability(const FieldspacePoint &targetPoint,
               StabilityConstraint constraint = StabilityConstraint::generous) {
  return targetPoint.GetBounce() < 0 ||
         targetPoint.GetBounce() > static_cast<double>(constraint);
}

} // namespace EVADE
