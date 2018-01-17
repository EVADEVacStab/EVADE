#ifndef OPTIMIZATIONPOLICIES_NOOPTIMIZATION_H
#define OPTIMIZATIONPOLICIES_NOOPTIMIZATION_H
/** @file */
#include <vector>

/**
 * Trivial OptimizationPolicy showing the required interface.
 */
class OptimizationNone {
public:

  /**
   * Runs the optimization. In this case this does nothing and simply returns the value of the objective at the initial point.
   * @param  initialPoint the initial point for th optimization
   * @param  objective    the function/functor to optimize
   * @return              the value at the initial point
   */
  template<class Objective>
  double Run(
      const std::vector<double>& initialPoint,
      const Objective&           objective) {
    return objective(initialPoint);
  }
};


#endif
