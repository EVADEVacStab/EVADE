#pragma once

#include "EVADE/Fieldspace/Point.hpp"
#include <vector>

namespace EVADE {

namespace Fieldspace {

class Direction {
public:
  static constexpr double atolDist = 0;
  static constexpr double rtolDist = 1e-5;

  Direction(Point origin, Point target);

  const Point & Origin() const;
  const Point & Target() const;

  std::vector<double> Dir() const;
  double Distance() const;

  friend bool operator==(const Direction &a, const Direction &b);
  friend bool operator<(const Direction &a, const Direction &b);

private:
  Point origin_;
  Point target_;
  std::vector<double> dir_;
  double distance_;
};

/** @relates Direction
 * Canonical implementation in terms of operator==().
 */
inline bool operator!=(const Direction &a, const Direction &b) {
  return !(a == b);
}

/** @relates Direction
 * Canonical implementation in terms of operator<().
 */
inline bool operator>(const Direction &a, const Direction &b) { return b < a; }

/** @relates Direction
 * Canonical implementation in terms of operator<().
 */
inline bool operator<=(const Direction &a, const Direction &b) {
  return !(b < a);
}

/** @relates Direction
 * Canonical implementation in terms of operator<().
 */
inline bool operator>=(const Direction &a, const Direction &b) {
  return !(a < b);
}

} // namespace Fieldspace
} // namespace EVADE
