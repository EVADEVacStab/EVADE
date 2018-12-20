#pragma once

#include "EVADE/Fieldspace/Direction.hpp"

namespace EVADE {

/**
 * Status codes for the bounce. If the bounce has a negative value it will
 * correspond to one of these status codes.
 */
enum class BounceCode {
  uncalculated = -1, //!< The bounce has not yet been calculated, should never
                     //! appear in the output.
  initial = -2, //!< This point is the initial vacuum, no tunneling possible.
  initDegenerate = -3, //!< This point is degenerate with the initial vacuum, no
                       //! tunneling possible.
  notDeeper = -4,      //!< There is no deeper minimum in this direction.
  unbounded = -5       //!< The potential is unbounded in this direction.
};

namespace Fieldspace {

class TunnellingDir : public Direction {
public:
  static constexpr double atolB = 0.1;
  static constexpr double rtolB = 1e-3;

  TunnellingDir(double B, Direction dir);
  TunnellingDir(BounceCode B, Direction dir);

  double B() const;

  friend bool operator==(const TunnellingDir &a, const TunnellingDir &b);
  friend bool operator<(const TunnellingDir &a, const TunnellingDir &b);
private:
  double B_;
};

/** @relates TunnellingDir
 * Canonical implementation in terms of operator==().
 */
inline bool operator!=(const TunnellingDir &a, const TunnellingDir &b) {
  return !(a == b);
}

/** @relates TunnellingDir
 * Canonical implementation in terms of operator<().
 */
inline bool operator>(const TunnellingDir &a, const TunnellingDir &b) {
  return b < a;
}

/** @relates TunnellingDir
 * Canonical implementation in terms of operator<().
 */
inline bool operator<=(const TunnellingDir &a, const TunnellingDir &b) {
  return !(b < a);
}

/** @relates TunnellingDir
 * Canonical implementation in terms of operator<().
 */
inline bool operator>=(const TunnellingDir &a, const TunnellingDir &b) {
  return !(a < b);
}
} // namespace Fieldspace
} // namespace EVADE
