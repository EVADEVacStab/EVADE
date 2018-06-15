#include "EVADE/TunnelingCalculator.hpp"

#include <algorithm>
#include <vector>

#include "EVADE/Utilities/SolverUtils.hpp"

std::vector<double> EVADE::Detail::ToDirection(const FieldspacePoint &from,
                                               const FieldspacePoint &to) {
  if (from != to) {
    std::vector<double> direction(from.size());
    std::transform(to.begin(), to.end(), from.begin(), direction.begin(),
                   [](double toE, double fromE) { return toE - fromE; });

    Utilities::Normalize(direction);
    return direction;
  } else {
    return std::vector<double>(from.size(), 0.);
  }
}
