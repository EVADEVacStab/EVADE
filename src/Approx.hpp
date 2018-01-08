#ifndef APPROX_H
#define APPROX_H

#include <type_traits>
class Approx {
private:
  bool EqualityImplementation(double other) const;

public:
  explicit Approx(double value);

  template<typename T, typename = typename std::enable_if<std::is_constructible<double, T>::value>::type>
  explicit Approx(T const& value) : Approx(static_cast<double>(value))
  {}

  // sets relative and absulute tolerance for an approx object
  Approx& Rel(double relTol);

  Approx& Abs(double absTol);

  // nontrivial operator< and operator==
  friend bool operator <(double        lhs,
                         const Approx& rhs);

  friend bool operator <(const Approx& lhs,
                         double        rhs);

  friend bool operator ==(double        lhs,
                          const Approx& rhs);

  // canonical form for the other relational operators
  friend bool operator ==(
      const Approx& lhs,
      double        rhs) {
    return rhs == lhs;
  }

  friend bool operator !=(
      double        lhs,
      const Approx& rhs) {
    return !(lhs == rhs);
  }

  friend bool operator !=(
      const Approx& lhs,
      double        rhs) {
    return !(lhs == rhs);
  }

  friend bool operator >(
      double        lhs,
      const Approx& rhs) {
    return rhs < lhs;
  }

  friend bool operator >(
      const Approx& lhs,
      double        rhs) {
    return rhs < lhs;
  }

  friend bool operator <=(
      double        lhs,
      const Approx& rhs) {
    return !(lhs > rhs);
  }

  friend bool operator <=(
      const Approx& lhs,
      double        rhs) {
    return !(lhs > rhs);
  }

  friend bool operator >=(
      double        lhs,
      const Approx& rhs) {
    return !(lhs < rhs);
  }

  friend bool operator >=(
      const Approx& lhs,
      double        rhs) {
    return !(lhs < rhs);
  }

private:
  double relTol_;
  double absTol_;
  double value_;
};

#endif
