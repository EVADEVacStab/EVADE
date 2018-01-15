#include "EVADE/BouncePolicies/BounceQuartic.hpp"

static constexpr double pi = 3.141592653589793238462643383279502884197169399375105820974944592307816406286;

#include <cassert>
#include <cmath>

double QuarticBounce(
    double msq,
    double A,
    double lam) {
  if (A < 0) {
    A = std::abs(A);
  }
  assert(msq > 0);
  assert(lam > 0);
  assert(msq < A * A / 4. / lam);

  using std::pow;
  static constexpr double al_1 = 13.832;
  static constexpr double al_2 = -10.819;
  static constexpr double al_3 = 2.0765;

  double delta = 8. * lam * msq / A / A;
  return pi * pi / 3. / lam * pow(2 - delta, -3) * (al_1 * delta + al_2 * pow(delta, 2) + al_3 * pow(delta, 3));
}
