#pragma once

#include <vector>

namespace EVADE {

namespace Fieldspace {

class Point {
public:
  Point(const std::vector<double> &fieldValues, double potentialValue);

  bool Degenerate(const Point &comp) const;
  bool EqualFields(const Point &comp) const;
  const std::vector<double> &Fields() const;
  double V() const;

  static constexpr double atolFields = 0.1;
  static constexpr double rtolFields = 1e-3;
  static constexpr double atolV = 10;
  static constexpr double rtolV = 1e-6;

  friend bool operator==(const Point &a, const Point &b);
  friend bool operator<(const Point &a, const Point &b);

private:
  const std::vector<double> fields_;
  const double V_;
};

/** @relates Point
 * Canonical implementation in terms of operator==().
 */
inline bool operator!=(const Point &a, const Point &b) { return !(a == b); }

/** @relates Point
 * Canonical implementation in terms of operator<().
 */
inline bool operator>(const Point &a, const Point &b) { return b < a; }

/** @relates Point
 * Canonical implementation in terms of operator<().
 */
inline bool operator<=(const Point &a, const Point &b) { return !(b < a); }

/** @relates Point
 * Canonical implementation in terms of operator<().
 */
inline bool operator>=(const Point &a, const Point &b) { return !(a < b); }

} // namespace Fieldspace
} // namespace EVADE
