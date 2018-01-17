#ifndef BOUNCEPOLICIES_QUARTICBOUNCE_H
#define BOUNCEPOLICIES_QUARTICBOUNCE_H
/** @file */
#include <vector>

/** @relates BounceQuartic
 * This function calculates the bounce along a path given by a quartic polynomial
 * \f$ \mathrm{lam} x^4 - \mathrm{a} x^3 + \mathrm{msq} x^2 \f$.
 * The initial vacuum is at \f$x=0\f$ and the coefficients have to be such that there exists a deeper minimum in the x>0 region.
 * This only works if the path is *appropriately normalized*!
 * For more information see [hep-ph/9302321](https://arxiv.org/abs/hep-ph/9302321).
 * @param  msq quadratic coefficient
 * @param  a   cubic coefficient
 * @param  lam quartic coefficient
 * @return     the bounce along the path
 */
double QuarticBounce(double msq,
                     double a,
                     double lam);


/**
 * Template class to calculate the bounce for a quartic polynomial potential.
 * @tparam Model The model to use. This has to provide Msq, A and Lam member functions taking a direction as an argument.
 */
template<class Model>
class BounceQuartic : public Model {
public:

  /**
   * Constructor which initializes the Model with the given parameters.
   * @param parameters the model parameters
   */
  BounceQuartic(const std::vector<double>& parameters) : Model{parameters} {}

  /**
   * Takes a direction and calculates the QuarticBounce() in this direction using the coefficients supplied by the Model.
   * @return the bounce
   */
  double operator()(const std::vector<double>& direction) const {
    return QuarticBounce(
      Model::Msq(direction),
      Model::A(direction),
      Model::Lam(direction)
      );
  }
};



#endif
