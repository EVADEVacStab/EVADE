#include "FieldspacePoint.hpp"

#include <ostream>
#include <iomanip>
#include <numeric>
#include "AlmostEqualRelAbs.hpp"

double FieldspacePoint::compPotRel_   = 1e-10;
double FieldspacePoint::compPotAbs_   = 100.;
double FieldspacePoint::compFieldRel_ = 1e-3;
double FieldspacePoint::compFieldAbs_ = 1.;

void FieldspacePoint::set_compEps(
    double compPotRel,
    double compPotAbs,
    double compFieldRel,
    double compFieldAbs) {
  compPotRel_   = compPotRel;
  compPotAbs_   = compPotAbs;
  compFieldRel_ = compFieldRel;
  compFieldAbs_ = compFieldAbs;
}



FieldspacePoint::FieldspacePoint(
  const std::vector<double>& fields,
  double                     pot) :
  fields_{fields},
  pot_{pot}
{}

FieldspacePoint::FieldspacePoint(
  std::vector<double>&& fields,
  double                pot) :
  fields_{std::move(fields)},
  pot_{pot}
{}

double FieldspacePoint::get_pot() const noexcept {
  return pot_;
}



const std::vector<double>& FieldspacePoint::get_fields() const noexcept {
  return fields_;
}



std::vector<double>::const_iterator FieldspacePoint::begin() const noexcept {
  return fields_.begin();
}



std::vector<double>::const_iterator FieldspacePoint::end() const noexcept {
  return fields_.end();
}



size_t FieldspacePoint::size() const noexcept {
  return fields_.size();
}



bool operator<(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  if (!AlmostEqualRelAbs<double>(FieldspacePoint::compPotRel_, FieldspacePoint::compPotAbs_)(lhs.get_pot(), rhs.get_pot())) {
    return lhs.get_pot() < rhs.get_pot();
  }
  return std::lexicographical_compare(
    lhs.begin(), lhs.end(),
    rhs.begin(), rhs.end(),
    StrictLargerRelAbs<double>(FieldspacePoint::compFieldRel_, FieldspacePoint::compFieldAbs_));
}



std::ostream& operator<<(
    std::ostream&          os,
    const FieldspacePoint& obj) {
  os << std::setw(7) << obj.get_pot();
  for (auto x : obj) {
    os << std::setw(7) << "\t" << x;
  }
  return os;
}
