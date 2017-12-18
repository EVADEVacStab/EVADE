#include "Utilities.hpp"

#include <cassert>
#include <numeric>

bool is_real_vector(std::vector<std::complex<double> > vec) {
  for (const auto& x : vec) {
    if (std::abs(x.imag()) > 1e-10) {
      return false;
    }
  }
  return true;
}



std::vector<double> real_part(std::vector<std::complex<double> > vec) {
  std::vector<double> result(vec.size());
  for (std::size_t i = 0; i != result.size(); i++) {
    result[i] = vec[i].real();
  }
  return result;
}



void normalize(std::vector<double>& vec) {
  double norm = std::sqrt(std::accumulate(vec.begin(), vec.end(), 0.0, [](double l, double r) { return l + r * r; }));

  assert(std::abs(norm) > 0.);
  for (auto& x : vec) {
    x /= norm;
  }
}
