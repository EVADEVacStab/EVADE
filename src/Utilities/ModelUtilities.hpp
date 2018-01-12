#ifndef MODELS_MODELUTILITIES_H
#define MODELS_MODELUTILITIES_H
/** @file */

#include <algorithm>
#include <vector>

/**
 * Constructs a vector of bools where every true signals that the value of source at that location does not appear in targets.
 * @param  targets container of targets
 * @param  source  container of the source values
 * @return         return[i] is true if source[i] is not in targets
 */
template<class T>
std::vector<bool> NotInUnion(
    const T& targets,
    const T& source) {
  std::vector<bool> result(source.size(), false);
  for (size_t i = 0; i != result.size(); ++i) {
    if (std::find(targets.begin(), targets.end(), source[i]) == targets.end()) {
      result[i] = true;
    }
  }
  return result;
}



#endif
