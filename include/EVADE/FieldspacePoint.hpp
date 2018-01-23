#ifndef FIELDSPACEPOINT_H
#define FIELDSPACEPOINT_H

/** @file */

#include <vector>
#include <iosfwd>

/**
 * A utility class containing a vector of fields with a corresponding value of
 * the potential at that point. This defines an operator< which orders them by V
 * first, the fields second and includes a check for approximate equality. This
 * way FieldspacePoints can be put into an std::set wich eliminates duplicates
 * (in the physical sense) and sorts them deepest first.
 */
class FieldspacePoint
{
  const std::vector<double> fields_;
  const double pot_;

  static double compPotRel_;
  static double compPotAbs_;
  static double compFieldRel_;
  static double compFieldAbs_;

  bool EqualPot(const FieldspacePoint& comp) const;
  bool EqualFields(const FieldspacePoint& comp) const;

public:

  /**
   * Compares two fieldspace points. Uses Approx for the comparisons with the
   * tolerances given by set_compEps().
   */
  friend bool operator==(const FieldspacePoint& lhs,
                         const FieldspacePoint& rhs);

  /**
   * Compares two fieldspace points. Uses Approx for the comparisons and sorts
   * by the value of the potential first and inverted lexicographically by the
   * field values second. This imposes a strict deepest potential value and
   * positive field values first ordering.
   */
  friend bool operator<(const FieldspacePoint& lhs,
                        const FieldspacePoint& rhs);

  /**
   * Constructs a FieldspacePoint.
   * @param  fields field values
   * @param  pot    corresponding value of the potential
   */
  explicit FieldspacePoint(
    const std::vector<double>& fields,
    double                     pot);

  /**
   * Constructs a FieldspacePoint.
   * @param  fields field values
   * @param  pot    corresponding value of the potential
   */
  explicit FieldspacePoint(
    std::vector<double>&& fields,
    double                pot);

  /**
   * Get the value of the potential.
   * @return value at this FieldspacePoint
   */
  double get_pot() const noexcept;

  /**
   * Get the fields.
   * @return field values for this FieldspacePoint.
   */
  const std::vector<double>& get_fields() const noexcept;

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
   * @param compPotRel   relative tolerance for comparisons of potential values
   * @param compPotAbs   absolute tolerance for comparisons of potential values
   * @param compFieldRel relative tolerance for comparisons of field values
   * @param compFieldAbs absolute tolerance for comparisons of field values
   */
  static void set_compEps(double compPotRel = 1e-5,
                          double compPotAbs = 100.,
                          double compFieldRel = 1e-3,
                          double compFieldAbs = 0.1);
};

/** @relates FieldspacePoint
 * Stream operator to print a FieldspacePoint.
 * Prints the potential value first and the fields second all seperated by tabs.
 * @param os  the output stream
 * @param obj the FieldspacePoint to print
 * @return    the output stream
 */
std::ostream& operator<<(std::ostream&          os,
                         const FieldspacePoint& obj);

/** @relates FieldspacePoints
 * Canonical implementation.
 */
inline bool operator!=(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return !(lhs == rhs);
}



/** @relates FieldspacePoints
 * Canonical implementation.
 */
inline bool operator>(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return rhs < lhs;
}



/** @relates FieldspacePoints
 * Canonical implementation.
 */
inline bool operator<=(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return !(lhs > rhs);
}



/** @relates FieldspacePoints
 * Canonical implementation.
 */
inline bool operator>=(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  return !(lhs < rhs);
}



/** @relates FieldspacePoints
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
