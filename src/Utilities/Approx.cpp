#include "Approx.hpp"

#include <limits>
#include <cmath>
#include <algorithm>

Approx::Approx(double value)
  :   relTol_(std::numeric_limits<float>::epsilon() * 100),
      absTol_(0.0),
      value_(value)
{}

bool Approx::EqualityImplementation(double other) const {
  // std::abs(value_ - other) <= absTol_ in an inf safe way
  if ((value_ + absTol_ >= other) && (other + absTol_ >= value_)) {
    return true;
  }

  // all infs in values are handled by the absolute comparison
  if (std::isinf(value_) || std::isinf(other)) {
    return false;
  }

  if (std::abs(value_ - other) <= std::max(std::abs(value_), std::abs(other)) * relTol_) {
    return true;
  }
  return false;
}



Approx& Approx::Rel(double relTol) {
  // a relative tolerance of 2.0 contains the whole range (both signs)
  relTol_ = std::min(std::abs(relTol), 2.);
  return *this;
}



Approx& Approx::Abs(double absTol) {
  absTol_ = std::abs(absTol);
  return *this;
}



bool operator ==(
    double        lhs,
    const Approx& rhs) {
  return rhs.EqualityImplementation(lhs);
}



bool operator <(
    double        lhs,
    Approx const& rhs) {
  return lhs < rhs.value_ && lhs != rhs;
}



bool operator <(
    Approx const& lhs,
    double        rhs) {
  return lhs.value_ < rhs && lhs != rhs;
}
