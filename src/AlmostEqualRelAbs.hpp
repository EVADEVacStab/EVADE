#ifndef ALMOSTEQUALRELABS_H
#define ALMOSTEQUALRELABS_H

#include <utility>
#include <cmath>
#include <algorithm>

/**
 * A predicate class to compare T objects for equality with a given absolute and relative tolerance.
 * T needs to support operator<, operator-, operator* and have an abs function.
 * @param maxdiff_rel allowed relative tolerance
 * @param maxdiff_abs allowed absolute tolerance
 */
template<typename T>
class AlmostEqualRelAbs {
public:
  AlmostEqualRelAbs(
    T maxdiffRel,
    T maxdiffAbs) : drel{std::move(maxdiffRel)},
                    dabs{std::move(maxdiffAbs)}  {}
  bool operator()(
      const T& A,
      const T& B) const {
    using std::abs;
    T diff = abs(A - B);

    if (diff < dabs) {
      return true;
    }
    if (diff < std::max(abs(A), abs(B)) * drel) {
      return true;
    }
    return false;
  }

private:
  const T drel;
  const T dabs;
};


/**
 * Predicate class to compare T objects for strict ordering given an absolute and relative tolerance whithin which objects should be considered equal.
 * T needs to fulfill the requirements of AlmostEqualRelAbs.
 * @param maxdiff_rel relative tolerance for equality check
 * @param maxdiff_abs absolute tolerance for equality check
 */
template<typename T>
class StrictSmallerRelAbs {
public:
  StrictSmallerRelAbs(
    T maxdiffRel,
    T maxdiffAbs) : equal{
                          std::move(maxdiffRel),
                          std::move(maxdiffAbs)
                          }  {}
  bool operator()(
      const T& A,
      const T& B) const {
    return A < B && !equal(A, B);
  }

private:
  const AlmostEqualRelAbs<T> equal;
};

/**
 * Predicate class to compare T objects for strict ordering given an absolute and relative tolerance whithin which objects should be considered equal.
 * T needs to fulfill the requirements of AlmostEqualRelAbs.
 * @param maxdiff_rel relative tolerance for equality check
 * @param maxdiff_abs absolute tolerance for equality check
 */
template<typename T>
class StrictLargerRelAbs {
public:
  StrictLargerRelAbs(
    T maxdiffRel,
    T maxdiffAbs) : equal{
                          std::move(maxdiffRel),
                          std::move(maxdiffAbs)
                          } {}
  bool operator()(
      const T& A,
      const T& B) const {
    return B < A && !equal(A, B);
  }

private:
  const AlmostEqualRelAbs<T> equal;
};

#endif
