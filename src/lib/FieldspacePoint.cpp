#include "EVADE/FieldspacePoint.hpp"

#include "EVADE/Utilities/Approx.hpp"

#include <algorithm>
#include <utility>
#include <stdexcept>
#include <ostream>
#include <sstream>

double EVADE::FieldspacePoint::rtolPot_ = -1;
double EVADE::FieldspacePoint::atolPot_;
double EVADE::FieldspacePoint::rtolFields_;
double EVADE::FieldspacePoint::atolFields_;
double EVADE::FieldspacePoint::rtolBounce_;
double EVADE::FieldspacePoint::atolBounce_;

void EVADE::FieldspacePoint::SetTol(double rtolPot, double atolPot,
                                    double rtolFields, double atolFields,
                                    double rtolBounce, double atolBounce) {
  rtolPot_ = rtolPot;
  atolPot_ = atolPot;
  rtolFields_ = rtolFields;
  atolFields_ = atolFields;
  rtolBounce_ = rtolBounce;
  atolBounce_ = atolBounce;
}

EVADE::FieldspacePoint::FieldspacePoint(const std::vector<double> &fields,
                                        double pot, double bounce)
    : fields_{fields}, pot_{pot}, bounce_{bounce} {
  if (rtolPot_ < 0) {
    SetTol();
  }
}

EVADE::FieldspacePoint::FieldspacePoint(std::vector<double> &&fields,
                                        double pot, double bounce)
    : fields_{std::move(fields)}, pot_{pot}, bounce_{bounce} {
  if (rtolPot_ < 0) {
    SetTol();
  }
}

double EVADE::FieldspacePoint::GetPot() const noexcept { return pot_; }

const std::vector<double> &EVADE::FieldspacePoint::GetFields() const noexcept {
  return fields_;
}

double EVADE::FieldspacePoint::GetBounce() const noexcept { return bounce_; }

void EVADE::FieldspacePoint::SetBounce(double value) noexcept {
  bounce_ = value;
}

void EVADE::FieldspacePoint::SetBounce(BounceCode status) noexcept {
  bounce_ = static_cast<double>(status);
}

std::vector<double>::const_iterator EVADE::FieldspacePoint::begin() const
    noexcept {
  return fields_.begin();
}

std::vector<double>::const_iterator EVADE::FieldspacePoint::end() const
    noexcept {
  return fields_.end();
}

size_t EVADE::FieldspacePoint::size() const noexcept { return fields_.size(); }

bool EVADE::FieldspacePoint::EqualPot(const FieldspacePoint &comp) const {
  return Utilities::Approx(pot_).Rel(rtolPot_).Abs(atolPot_) == comp.pot_;
}

bool EVADE::FieldspacePoint::EqualFields(const FieldspacePoint &comp) const {
  auto fieldEqual = [](double a, double b) -> bool {
    return a == Utilities::Approx(b).Rel(rtolFields_).Abs(atolFields_);
  };

  return std::equal(fields_.begin(), fields_.end(), comp.begin(), fieldEqual);
}

bool EVADE::FieldspacePoint::EqualBounce(const FieldspacePoint &comp) const {
  if ((bounce_ < 0) && (comp.bounce_ < 0)) {
    return true;
  }
  return Utilities::Approx(bounce_).Rel(rtolBounce_).Abs(atolBounce_) ==
         comp.bounce_;
}

bool EVADE::operator==(const FieldspacePoint &lhs, const FieldspacePoint &rhs) {
  if (lhs.size() != rhs.size()) {
    throw std::out_of_range(
        "Cannot compare FieldspacePoints of different sizes (" +
        std::to_string(lhs.size()) + " vs " + std::to_string(rhs.size()) +
        ").");
  }
  return lhs.EqualPot(rhs) && lhs.EqualFields(rhs) && lhs.EqualBounce(rhs);
}

bool EVADE::operator<(const FieldspacePoint &lhs, const FieldspacePoint &rhs) {
  if (lhs != rhs) {
    if (lhs.EqualBounce(rhs)) {
      if (lhs.EqualPot(rhs)) {
        auto fieldComp = [](double a, double b) -> bool {
          return a > Utilities::Approx(b)
                         .Rel(FieldspacePoint::rtolFields_)
                         .Abs(FieldspacePoint::atolFields_);
        };

        return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(),
                                            rhs.end(), fieldComp);
      } else {
        return lhs.pot_ < rhs.pot_;
      }
    } else {
      if (lhs.bounce_ < 0) {
        return false;
      } else if (rhs.bounce_ < 0) {
        return true;
      } else {
        return lhs.bounce_ < rhs.bounce_;
      }
    }
  } else {
    return false;
  }
}

bool EVADE::FieldspacePoint::PotentialDegenerate(const FieldspacePoint &comp) {
  return EqualPot(comp);
}

std::string
EVADE::FieldspacePoint::ToString(bool printLabels, bool showInvalidBounces,
                                 int precision,
                                 const std::string &seperator) const {
  std::stringstream ss;

  ss.precision(precision);
  if (showInvalidBounces || (bounce_ > 0)) {
    if (printLabels) {
      ss << "B: ";
    }
    ss << bounce_ << seperator;
  }
  if (printLabels) {
    ss << "V: ";
  }
  ss << pot_ << seperator;
  if (printLabels) {
    ss << std::endl << "fields: {";
  }
  for (size_t i = 0; i != fields_.size(); ++i) {
    if (i != 0) {
      ss << seperator;
    }
    ss << fields_[i];
  }
  if (printLabels) {
    ss << "}";
  }
  return ss.str();
}

std::ostream &EVADE::operator<<(std::ostream &os, const FieldspacePoint &obj) {
  os << obj.ToString();
  return os;
}

std::vector<double> &
EVADE::ReinsertZeroFields(std::vector<double> &reducedFields,
                          const std::vector<size_t> &nonZeroFields,
                          size_t nFields) {
  std::vector<double> result(nFields, 0);
  for (size_t i = 0; i != reducedFields.size(); ++i) {
    result[nonZeroFields[i]] = reducedFields[i];
  }
  std::swap(result, reducedFields);
  return reducedFields;
}
