#ifndef FIELDSPACEPOINT_H
#define FIELDSPACEPOINT_H

/** @file */

#include <vector>
#include <iosfwd>
#include <string>


/**
 * Status codes for the bounce. If the bounce has a negative value it will correspond to one of these status codes.
 */
enum class BounceCodes
{
  uncalculated   = -1, //< The bounce has not yet been calculated. Should never appear in the output.
  initial        = -2, //< This point is the initial vacuum, no tunneling possible.
  initDegenerate = -3, //< This point is degenerate with the initial vacuum, no tunneling possible.
  notDeeper      = -4, //< There is no deeper minimum un this direction.
  unbounded      = -5  //< The potential is unbounded in this direction.
};


/**
 * A utility class containing a vector of fields with a corresponding value of
 * the potential at that point. This defines comparison operators which order
 * them and check for approximate equality.
 */
class FieldspacePoint
{
  std::vector<double> fields_;
  double pot_;
  double bounce_;

  static double rtolPot_;
  static double atolPot_;
  static double rtolFields_;
  static double atolFields_;
  static double rtolBounce_;
  static double atolBounce_;


  bool EqualPot(const FieldspacePoint& comp) const;
  bool EqualFields(const FieldspacePoint& comp) const;
  bool EqualBounce(const FieldspacePoint& comp) const;

public:

  /**
   * Compares two fieldspace points. Uses Approx for the comparisons with the
   * tolerances given by SetTol().
   */
  friend bool operator==(const FieldspacePoint& lhs,
                         const FieldspacePoint& rhs);

  /**
   * Compares two fieldspace points.
   * First checks for approximate equality (operator==()) and then sorts by:
   *   1. the bounce, lowest first (if a bounce is present)
   *   2. the potential, lowest first
   *   3. the field values, inverted lexicographically (i.e.
   *   {1.,0.,-1.} before {-1.,0.,1.})
   *
   * This imposes a strict ordering with the physically most interesting points
   * first.
   */
  friend bool operator<(const FieldspacePoint& lhs,
                        const FieldspacePoint& rhs);

  /**
   * Checks if the this points value of the potential is equal within numerical
   * tolerance to the given point.
   * @param  comp the point to compare with
   * @return      is this degenerate with comp
   */
  bool PotentialDegenerate(const FieldspacePoint& comp);

  /**
   * Constructs a FieldspacePoint.
   * @param  fields field values
   * @param  pot    corresponding value of the potential
   * @param  bounce the value of the bounce action when tunneling to this FieldspacePoint
   */
  explicit FieldspacePoint(
    const std::vector<double>& fields,
    double                     pot,
    double                     bounce = static_cast<double>(BounceCodes::uncalculated));

  /**
   * Constructs a FieldspacePoint.
   * @param  fields field values
   * @param  pot    corresponding value of the potential
   * @param  bounce the value of the bounce action when tunneling to this FieldspacePoint
   */
  explicit FieldspacePoint(
    std::vector<double>&& fields,
    double                pot,
    double                bounce = static_cast<double>(BounceCodes::uncalculated));

  /**
   * Get the value of the potential.
   * @return value at this FieldspacePoint
   */
  double GetPot() const noexcept;

  /**
   * Get the fields.
   * @return field values for this FieldspacePoint
   */
  const std::vector<double>& GetFields() const noexcept;

  /**
   * Get the bounce.
   * @return bounce for this FieldspacePoint
   */
  double GetBounce() const noexcept;

  /**
   * Set the bounce.
   * @param value bounce for this FieldspacePoint
   */
  void SetBounce(double value) noexcept;

  /**
   * Set the bounce to a special value.
   * @param status status code to set
   */
  void SetBounce(BounceCodes status) noexcept;

  /**
   * Allow iteration over the field values.
   * @return iterator to the first field
   */
  std::vector<double>::const_iterator begin() const noexcept;

  /**
   * Allow iteration over the field values.
   * @return iterator past the last field
   */
  std::vector<double>::const_iterator end() const noexcept;

  /**
   * Dimensionality of the Fieldspace
   * @return number of fields
   */
  size_t size() const noexcept;

  /**
   * Set the tolerances used in the Approx comparison of FieldspacePoints.
   * @param rtolPot   relative tolerance for comparisons of potential values
   * @param atolPot   absolute tolerance for comparisons of potential values
   * @param rtolFields relative tolerance for comparisons of field values
   * @param atolFields absolute tolerance for comparisons of field values
   * @param rtolBounce relative tolerance for comparisons of bounce values
   * @param atolBounce absolute tolerance for comparisons of bounce values
   */
  static void SetTol(double rtolPot = 1e-5,
                     double atolPot = 100.,
                     double rtolFields = 1e-3,
                     double atolFields = 0.1,
                     double rtolBounce = 1e-3,
                     double atolBounce = 0.1);


  /**
   * Converts a FieldspacePoint into a string.
   * Includes the bounce (if present), potential value and field vector.
   * @param  printLabels        If true, formats the output with labels and braces around the field vector, else, simply outputs the values.
   * @param  showInvalidBounces Include the value of the bounce even if it is negative. Negative values are reserved for status information.
   * @param  precision          The floating point precision to use.
   * @param  seperator          The seperator betweent the individual values.
   * @return                    A string representation of the FieldspacePoint.
   */
  std::string ToString(
    bool               printLabels = true,
    bool               showInvalidBounces = true,
    int                precision = 6,
    const std::string& seperator = ", ") const;
};

/** @relates FieldspacePoint
 * Stream operator to print a FieldspacePoint.
 * Uses the default formatted FieldspacePoint::ToString().
 * @param os  the output stream
 * @param obj the FieldspacePoint to print
 * @return    the output stream
 */
std::ostream& operator<<(std::ostream&          os,
                         const FieldspacePoint& obj);

/** @relates FieldspacePoint
 * Canonical implementation in terms of operator==().
 */
inline bool operator!=(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return !(lhs == rhs);
}



/** @relates FieldspacePoint
 * Canonical implementation in terms of operator<().
 */
inline bool operator>(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return rhs < lhs;
}



/** @relates FieldspacePoint
 * Canonical implementation in terms of operator<().
 */
inline bool operator<=(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return !(rhs < lhs);
}



/** @relates FieldspacePoint
 * Canonical implementation in terms of operator<().
 */
inline bool operator>=(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return !(lhs < rhs);
}



/** @relates FieldspacePoint
 * Reinsert previously dropped fields which are zero.
 * @param reducedFields the non-zero Fields
 * @param nonZeroFields the indices of the non-zero fields in the original
 * fieldspace
 * @param nFields       the dimensionality of the origina fieldspace
 */
std::vector<double>& ReinsertZeroFields(
  std::vector<double>&       reducedFields,
  const std::vector<size_t>& nonZeroFields,
  size_t                     nFields);


#endif
