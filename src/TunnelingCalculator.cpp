#include "EVADE/TunnelingCalculator.hpp"

#include <algorithm>
#include <cassert>
#include <vector>

#include "SolverUtils.hpp"


std::vector<double> ToDirection(
    const FieldspacePoint& from,
    const FieldspacePoint& to) {
  assert(from.size() == to.size());

  std::vector<double> direction(from.size());
  std::transform(
    to.begin(), to.end(), from.begin(), direction.begin(), [](double toE, double fromE) { return toE - fromE; });

  Normalize(direction);
  return direction;
}
