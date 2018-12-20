#pragma once

#include "EVADE/Fieldspace/Direction.hpp"

namespace EVADE {
namespace Fieldspace {

struct TunnellingDir : public Direction {
  const double B;

  static constexpr double atolB = 0.1;
  static constexpr double rtolB = 1e-3;

  TunnellingDir(double B, Direction dir);
};

/** @relates TunnellingDir
 * @brief Compares TunnellingDirs for approximate equality.
 * Uses EVADE::Utilities::Approx and the appropriate tolerances.
 * @param a first object
 * @param b second object
 */
bool operator==(const TunnellingDir &a, const TunnellingDir &b);
bool operator<(const TunnellingDir &a, const TunnellingDir &b);

/** @relates TunnellingDir
 * Canonical implementation in terms of operator==().
 */
inline bool operator!=(const TunnellingDir &a, const TunnellingDir &b) {
  return !(a == b);
}

/** @relates TunnellingDir
 * Canonical implementation in terms of operator<().
 */
inline bool operator>(const TunnellingDir &a, const TunnellingDir &b) {
  return b < a;
}

/** @relates TunnellingDir
 * Canonical implementation in terms of operator<().
 */
inline bool operator<=(const TunnellingDir &a, const TunnellingDir &b) {
  return !(b < a);
}

/** @relates TunnellingDir
 * Canonical implementation in terms of operator<().
 */
inline bool operator>=(const TunnellingDir &a, const TunnellingDir &b) {
  return !(a < b);
}
} // namespace Fieldspace
} // namespace EVADE
