#ifndef FIELDSPACEPOINT_H
#define FIELDSPACEPOINT_H

#include <vector>
#include <iosfwd>

/**
 * A utility class containing a vector of fields with a corresponding value of the potential at that point.
 * This defines an operator< which orders them by V first the fields second and also includes a check for approximate equality.
 * This way FieldspacePoints can be put into an std::set wich eliminated duplicates (in the physical sense) and sorts them deepest first.
 * @param fields_in Vector of fields specifying the point in Fieldspace.
 * @param V_in      Value of the potential at the point.
 */
class FieldspacePoint
{
  const std::vector<double> fields_;
  const double pot_;

  static double compPotRel_;
  static double compPotAbs_;
  static double compFieldRel_;
  static double compFieldAbs_;

public:
  friend bool operator<(const FieldspacePoint& lhs,
                        const FieldspacePoint& rhs); // needs acess to the comp... static members

  FieldspacePoint(
    const std::vector<double>& fields,
    double                     pot);

  FieldspacePoint(
    std::vector<double>&& fields,
    double                pot);

  double get_pot() const noexcept;

  const std::vector<double>& get_fields() const noexcept;

  std::vector<double>::const_iterator begin() const noexcept;

  std::vector<double>::const_iterator end() const noexcept;

  size_t size() const noexcept;

  static void set_compEps(double compPotRel,
                          double compPotAbs,
                          double compFieldRel,
                          double compFieldAbs);
};


bool operator<(const FieldspacePoint& lhs,
               const FieldspacePoint& rhs);

std::ostream& operator<<(std::ostream&          os,
                         const FieldspacePoint& obj);



#endif
