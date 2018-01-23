#include "EVADE/FieldspacePoint.hpp"

#include <exception>
#include <ostream>
#include <iomanip>
#include <numeric>
#include "Approx.hpp"

double FieldspacePoint::compPotRel_   = 1e-5;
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



bool FieldspacePoint::EqualPot(const FieldspacePoint& comp) const {
  return Approx(pot_).Rel(compPotRel_).Abs(compPotAbs_) == comp.get_pot();
}



bool FieldspacePoint::EqualFields(const FieldspacePoint& comp) const {
  auto fieldEqual = [](double a, double b) -> bool {
                      return a == Approx(b).Rel(compFieldRel_).Abs(compFieldAbs_);
                    };

  return std::equal(
    fields_.begin(), fields_.end(),
    comp.begin(),
    fieldEqual);
}



bool operator==(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  if (lhs.size() != rhs.size()) {
    throw std::out_of_range("Cannot compare FieldspacePoints of different sizes (" +
                            std::to_string(lhs.size()) +
                            " vs " +
                            std::to_string(rhs.size()) +
                            ").");
  }
  return lhs.EqualPot(rhs) && lhs.EqualFields(rhs);
}



bool operator<(
    const FieldspacePoint& lhs,
    const FieldspacePoint& rhs) {
  if (lhs != rhs) {
    if (lhs.EqualPot(rhs)) {
      auto fieldComp = [](double a, double b) -> bool {
                         return a > Approx(b)
                                    .Rel(FieldspacePoint::compFieldRel_)
                                    .Abs(FieldspacePoint::compFieldAbs_);
                       };

      return std::lexicographical_compare(
        lhs.begin(), lhs.end(),
        rhs.begin(), rhs.end(),
        fieldComp);
    } else {
      return lhs.pot_ < rhs.pot_;
    }
  } else {
    return false;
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



std::vector<double>& ReinsertZeroFields(
    std::vector<double>&       reducedFields,
    const std::vector<size_t>& nonZeroFields,
    size_t                     nFields) {
  std::vector<double> result(nFields, 0);
  for (size_t i = 0; i != reducedFields.size(); ++i) {
    result[nonZeroFields[i]] = reducedFields[i];
  }
  std::swap(result, reducedFields);
  return reducedFields;
}
