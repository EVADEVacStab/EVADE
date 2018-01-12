#include "EVADE/StationarityConditions.hpp"

#include "ModelUtilities.hpp"

std::vector<bool> WhichFieldsAreZero(
    const std::vector<std::string>& nonZeroFields,
    const std::vector<std::string>& allFields) {
  return NotInUnion(nonZeroFields, allFields);
}
