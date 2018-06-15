#pragma once
/** @file */
#include <vector>

#include "EVADE/FieldspacePoint.hpp"

namespace EVADE {

namespace Optimization {
class Unoptimized;
}
namespace Bounce {
template <class> class Quartic;
}

namespace Detail {
/**
 * Gets the normalized direction pointing from one FieldspacePoint to another.
 * @param  from source point
 * @param  to   target point
 * @return      the direction to the target from the source
 */
std::vector<double> ToDirection(const FieldspacePoint &from,
                                const FieldspacePoint &to);
} // namespace Detail

/**
 * Template class to evaluate the stability of a model parameter point by
 * calculating the tunneling rates.
 * @tparam Model The model in use. This class uses static members of Model.
 * @tparam OptimizationPolicy The optimizations to perform on the direction of
 * the bounce.
 */
template <class Model, class OptimizationPolicy = Optimization::Unoptimized,
          template <class> class BouncePolicy = Bounce::Quartic>
class TunnelingCalculator : public OptimizationPolicy {
  BouncePolicy<Model> bounce_;
  FieldspacePoint initialVac_;

public:
  /**
   * Constructor which forwards the modeParams to the BouncePolicy and gets the
   * FieldspacePoint describing the initial vacuum from the model.
   * @param modelParams the model parameters
   */
  TunnelingCalculator(const std::vector<double> modelParams)
      : OptimizationPolicy{}, bounce_{modelParams},
        initialVac_{Model::InitialVacuum(modelParams),
                    Model::V(modelParams, Model::InitialVacuum(modelParams))} {}

  /**
   * Calculates the bounce according to BouncePolicy and OptimizationPolicy.
   * Calls OptimizationPolicy::Run with the direction from the initial vacuuum
   * to the target point and the BouncePolicy object as arguments.
   * If the argument is the initial vacuum its bounce value is instead set to
   * BounceCodes::initial. If the target point is degenerate with the
   * initial point it is set to BounceCodes::initDegenerate. If it is not deeper
   * it is set to BounceCodes::notDeeper.
   * @param  toPoint the target point
   * @return         the optimized bounce action
   */
  void CalculateBounce(FieldspacePoint &toPoint) {
    if (toPoint == initialVac_) {
      toPoint.SetBounce(BounceCodes::initial);
    } else if (toPoint.PotentialDegenerate(initialVac_)) {
      toPoint.SetBounce(BounceCodes::initDegenerate);
    } else if (toPoint.GetPot() < initialVac_.GetPot()) {
      std::vector<double> direction = Detail::ToDirection(initialVac_, toPoint);
      toPoint.SetBounce(OptimizationPolicy::Run(direction, bounce_));
    } else {
      toPoint.SetBounce(BounceCodes::notDeeper);
    }
  }
};

} // namespace EVADE
