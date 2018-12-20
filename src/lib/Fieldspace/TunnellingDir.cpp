#include "EVADE/Fieldspace/TunnellingDir.hpp"

#include "EVADE/Utilities/Approx.hpp"

namespace EVADE {
namespace Fieldspace {

TunnellingDir::TunnellingDir(double bounce, Direction direction)
    : Direction{std::move(direction)}, B_{bounce} {}

TunnellingDir::TunnellingDir(BounceCode bounce, Direction direction)
    : Direction{std::move(direction)}, B_{static_cast<double>(bounce)} {}

double TunnellingDir::B() const { return B_; }

bool operator==(const TunnellingDir &a, const TunnellingDir &b) {
  return (a.B_ == Utilities::Approx(b.B_)
                     .Abs(TunnellingDir::atolB)
                     .Rel(TunnellingDir::rtolB)) &&
         (static_cast<Direction>(a) == static_cast<Direction>(b));
}

bool operator<(const TunnellingDir &a, const TunnellingDir &b) {
  if (a == b)
    return false;
  if (a.B_ == Utilities::Approx(b.B_)
                 .Abs(TunnellingDir::atolB)
                 .Rel(TunnellingDir::rtolB))
    return static_cast<Direction>(a) < static_cast<Direction>(b);
  return a.B_ < b.B_;
}

} // namespace Fieldspace
} // namespace EVADE
