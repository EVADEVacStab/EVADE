#include "EVADE/StationarityConditions.hpp"

#include <algorithm>

std::vector<bool> WhichFieldsAreZero(
    const std::vector<std::string>& nonZeroFields,
    const std::vector<std::string>& allFields) {
  std::vector<bool> result(allFields.size(), false);
  for (size_t i = 0; i != allFields.size(); ++i) {
    if (std::find(nonZeroFields.begin(), nonZeroFields.end(), allFields[i]) == nonZeroFields.end()) {
      result[i] = true;
    }
  }
  return result;
}
