#pragma once

#include <string>
#include <vector>

namespace EVADE {
namespace Utilities {

/**
 * Looks for the target strings in the source vector and returns a list of
 * indices they can be found at.
 * @param  targets the target strings to look for
 * @param  source  the vector of strings the returned indices refer to
 * @return         the indices i such that source[i] is in target
 */
std::vector<size_t>
PositionsOfElementsIn(const std::vector<std::string> &targets,
                      const std::vector<std::string> &source);

} // namespace Utilities
} // namespace EVADE
