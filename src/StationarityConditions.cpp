#include "EVADE/StationarityConditions.hpp"

#include <algorithm>

std::vector<size_t> WhichFieldsAreZero(
    const std::vector<std::string>& nonZeroFields,
    const std::vector<std::string>& allFields) {
  std::vector<size_t> result;

  for (size_t i = 0; i < allFields.size(); ++i) {
    if (std::find(nonZeroFields.begin(), nonZeroFields.end(), allFields[i]) == nonZeroFields.end()) {
      result.push_back(i);
    }
  }
  return result;
}
