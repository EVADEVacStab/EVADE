#ifndef SCALINGPOLICIES_SCALINGNONE_H
#define SCALINGPOLICIES_SCALINGNONE_H
/** @file */
#include <vector>

#include "EVADE/Polynomial.hpp"

/**
 * ScalingPolicy to turn off all scaling.
 * Shows the minimal interface a ScalingPolicy has to provide.
 */
class ScalingNone {
public:

  /**
   * Do nothing.
   */
  void ScaleSystem(std::vector<Polynomial>& equations);

  /**
   * Do nothing.
   */
  void UnscaleSolutions(std::vector<std::vector<double> >& solutions);
};

#endif
