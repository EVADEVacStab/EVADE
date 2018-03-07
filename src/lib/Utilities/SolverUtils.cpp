#include "SolverUtils.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <string>

bool IsRealVector(const std::vector<std::complex<double> >& vec) {
  for (const auto& x : vec) {
    if (std::abs(x.imag()) > 1e-10) {
      return false;
    }
  }
  return true;
}



std::vector<double> RealPart(const std::vector<std::complex<double> >& vec) {
  std::vector<double> result(vec.size());
  for (std::size_t i = 0; i != result.size(); i++) {
    result[i] = vec[i].real();
  }
  return result;
}



void Normalize(std::vector<double>& vec) {
  double norm = std::sqrt(std::accumulate(vec.begin(), vec.end(), 0.0, [](double l, double r) { return l + r * r; }));

  assert(std::abs(norm) > 0.);
  for (auto& x : vec) {
    x /= norm;
  }
}



size_t FindStringLocationIn(
    const std::string&             target,
    const std::vector<std::string> storage) {
  size_t location = static_cast<size_t>(std::find(storage.begin(), storage.end(), target) - storage.begin());

  assert(location < storage.size());
  return location;
}



std::string RemoveDoubleSlashes(std::string path) {
  size_t loc = 0;

  while ((loc = path.find("//")) != std::string::npos) {
    path.replace(loc, 2, "/");
  }
  return path;
}
