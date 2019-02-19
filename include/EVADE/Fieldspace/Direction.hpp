#pragma once

#include "EVADE/Fieldspace/Point.hpp"
#include <vector>

namespace EVADE {

namespace Fieldspace {

namespace IO {
enum class PrintOrigin { yes, no };
}

class Direction {
public:
  static constexpr double atolDist = 0;
  static constexpr double rtolDist = 1e-5;

  Direction(Point origin, Point target);

  const Point &Origin() const;
  const Point &Target() const;

  std::vector<double> Dir() const;
  double Distance() const;

  friend bool operator==(const Direction &a, const Direction &b);
  friend bool operator<(const Direction &a, const Direction &b);

  /**
   * Converts a Direction into a string.
   * Includes the origin (optional) and target point.
   * @param  printOrigin       Include the origin point.
   * @param  printLabels        If true, formats the output with labels and
   * braces around the field vector, else, simply outputs the values.
   * @param  precision          The floating point precision to use (matches
   * Point::rTolV).
   * @param  separator          The separator betweent the individual values.
   * @return                    A string representation of the FieldspacePoint.
   */
  std::string ToString(IO::PrintOrigin printOrigin = IO::PrintOrigin::no,
                       IO::PrintLabels printLabels = IO::PrintLabels::yes,
                       int precision = 7,
                       const std::string &separator = ", ") const;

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
