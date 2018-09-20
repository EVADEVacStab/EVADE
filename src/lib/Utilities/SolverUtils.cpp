#include "EVADE/Utilities/SolverUtils.hpp"

#include "EVADE/Utilities/Approx.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>

bool EVADE::Utilities::IsReal(const std::complex<double> &x) {
  constexpr double absTol = 1e-7; // adjusted to what HOM4PS2 considers real
  return (Approx(x.imag()).Abs(absTol) == 0) ||
         (Approx(x.real()) != 0 &&
          Approx(x.imag() / x.real()).Abs(absTol) == 0);
}

bool EVADE::Utilities::IsRealVector(
    const std::vector<std::complex<double>> &vec) {
  for (const auto &x : vec) {
    if (!IsReal(x)) {
      return false;
    }
  }
  return true;
}

std::vector<double>
EVADE::Utilities::RealPart(const std::vector<std::complex<double>> &vec) {
  std::vector<double> result(vec.size());
  for (std::size_t i = 0; i != result.size(); i++) {
    result[i] = vec[i].real();
  }
  return result;
}

void EVADE::Utilities::Normalize(std::vector<double> &vec) {
  double norm =
      std::sqrt(std::accumulate(vec.begin(), vec.end(), 0.0,
                                [](double l, double r) { return l + r * r; }));

  assert(std::abs(norm) > 0.);
  for (auto &x : vec) {
    x /= norm;
  }
}

size_t
EVADE::Utilities::FindStringLocationIn(const std::string &target,
                                       const std::vector<std::string> storage) {
  size_t location = static_cast<size_t>(
      std::find(storage.begin(), storage.end(), target) - storage.begin());

  assert(location < storage.size());
  return location;
}

std::string EVADE::Utilities::RemoveDoubleSlashes(std::string path) {
  size_t loc = 0;

  while ((loc = path.find("//")) != std::string::npos) {
    path.replace(loc, 2, "/");
  }
  return path;
}
