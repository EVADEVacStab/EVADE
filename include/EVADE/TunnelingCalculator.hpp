#ifndef TUNNELING_BASE_H
#define TUNNELING_BASE_H
/** @file */
#include <vector>
#include <set>

#include "EVADE/FieldspacePoint.hpp"

class NoOptimization;
template<class>
class BounceQuartic;

/**
 * Gets the normalized direction pointing from one FieldspacePoint to another.
 * @param  from source point
 * @param  to   target point
 * @return      the direction to the target from the source
 */
std::vector<double> ToDirection(const FieldspacePoint& from,
                                const FieldspacePoint& to);


/**
 * Template class to evaluate the stability of a model parameter point by
 * calculating the tunneling rates.
 * @tparam Model The model in use. This class uses static members of Model.
 * @tparam OptimizationPolicy The optimizations to perform on the direction of
 * the bounce.
 */
template<class Model, class OptimizationPolicy = NoOptimization, template<class> class BouncePolicy = BounceQuartic>
class TunnelingCalculator : public OptimizationPolicy {
  BouncePolicy<Model> bounce_;
  FieldspacePoint initialVac_;
public:

  /**
   * Constructor which forwards the modeParams to the BouncePolicy and gets the
   * FieldspacePoint describing the initial vacuum from the model.
   * @param modelParams the model parameters
   */
  TunnelingCalculator(const std::vector<double> modelParams) :
    OptimizationPolicy{},
    bounce_{modelParams},
    initialVac_{
                Model::InitialVacuum(modelParams),
                Model::V(modelParams, Model::InitialVacuum(modelParams))} {}

  /**
   * Calculates the bounce according to BouncePolicy and OptimizationPolicy.
   * Calls OptimizationPolicy::Run with the direction from the initial vacuuum
   * to the target point and the BouncePolicy object as arguments.
   * @param  toPoint the target point
   * @return         the optimized bounce action
   */
  double CalculateBounce(const FieldspacePoint& toPoint) {
    std::vector<double> direction = ToDirection(initialVac_, toPoint);

    return OptimizationPolicy::Run(direction, bounce_);
  }

  std::vector<double> CalculateTunneling(const std::set<FieldspacePoint>& targets) {
    std::vector<double> results;

    auto it = targets.begin();

    while (*it < initialVac_) {
      results.push_back(CalculateBounce(*it));
      ++it;
    }
    return results;
  }
};



#endif
