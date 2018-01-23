#include "EVADE/FieldspacePoint.hpp"

#include <ostream>
#include <iomanip>
#include <numeric>
#include "Approx.hpp"

double FieldspacePoint::compPotRel_   = 1e-10;
double FieldspacePoint::compPotAbs_   = 100.;
double FieldspacePoint::compFieldRel_ = 1e-3;
double FieldspacePoint::compFieldAbs_ = 0.1;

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
  if (lhs.get_pot() == Approx(rhs.get_pot()).Rel(FieldspacePoint::compPotRel_).Abs(FieldspacePoint::compPotAbs_)) {
    auto fieldComp = [](double a, double b) -> bool {
                       return a > Approx(b).Rel(FieldspacePoint::compFieldRel_).Abs(FieldspacePoint::compFieldAbs_);
                     };
    return std::lexicographical_compare(
      lhs.begin(), lhs.end(),
      rhs.begin(), rhs.end(),
      fieldComp);
  } else {
    return lhs.get_pot() < Approx(rhs.get_pot()).Rel(FieldspacePoint::compPotRel_).Abs(FieldspacePoint::compPotAbs_);
  }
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
