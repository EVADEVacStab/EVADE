#ifndef BOUNCEPOLICIES_QUARTICBOUNCE_H
#define BOUNCEPOLICIES_QUARTICBOUNCE_H

#include <vector>

class QuarticBounce {
  static double Bounce(double msq,
                       double A,
                       double lam);

public:
  template<class ModelParam>
  static double CalculateBounce(
      const std::vector<double>& direction,
      const ModelParam&          model) {
    return bounce(
      model.Msq(direction),
      model.A(direction),
      model.lam(direction)
      );
  }
};

#endif
