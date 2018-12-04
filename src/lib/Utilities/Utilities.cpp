#include "EVADE/Utilities/Utilities.hpp"

#include <algorithm>

std::vector<size_t> EVADE::Utilities::PositionsOfElementsIn(
    const std::vector<std::string> &targets,
    const std::vector<std::string> &source) {
  std::vector<size_t> result;

  for (size_t i = 0; i < source.size(); ++i) {
    if (std::find(targets.begin(), targets.end(), source[i]) != targets.end()) {
      result.push_back(i);
    }
  }
  return result;
}
