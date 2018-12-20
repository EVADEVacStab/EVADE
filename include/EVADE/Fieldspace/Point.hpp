#pragma once

#include <iosfwd>
#include <vector>
#include <string>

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

  /**
   * Converts a FieldspacePoint into a string.
   * Includes the bounce (if present), potential value and field vector.
   * @param  printLabels        If true, formats the output with labels and
   * braces around the field vector, else, simply outputs the values.
   * @param  precision          The floating point precision to use.
   * @param  separator          The separator betweent the individual values.
   * @return                    A string representation of the FieldspacePoint.
   */
  std::string ToString(bool printLabels = true, int precision = 6,
                       const std::string &separator = ", ") const;

private:
  std::vector<double> fields_;
  double V_;
};

/** @relates FieldspacePoint
 * Stream operator to print a FieldspacePoint.
 * Uses the default formatted FieldspacePoint::ToString().
 * @param os  the output stream
 * @param obj the FieldspacePoint to print
 * @return    the output stream
 */
std::ostream &operator<<(std::ostream &os, const Fieldspace::Point &obj);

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
