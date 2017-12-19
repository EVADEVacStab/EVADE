#ifndef TUNNELINGPOLICIES_NOOPTIMIZATION_H
#define TUNNELINGPOLICIES_NOOPTIMIZATION_H

#include <vector>

template<class BouncePolicy>
class NoOptimization {
public:
  template<class ModelParam>
  static double CalculateTunneling(
      const std::vector<double>& direction,
      const ModelParam&          model) {
    return BouncePolicy(direction, model);
  }
};

#endif
