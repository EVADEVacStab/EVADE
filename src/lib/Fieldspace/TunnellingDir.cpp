#include "EVADE/Fieldspace/TunnellingDir.hpp"

#include "EVADE/Utilities/Approx.hpp"

namespace EVADE {
namespace Fieldspace {

TunnellingDir::TunnellingDir(double bounce, Direction direction)
    : Direction{std::move(direction)}, B{bounce} {}

bool operator==(const TunnellingDir &a, const TunnellingDir &b) {
  return (a.B == Utilities::Approx(b.B)
                     .Abs(TunnellingDir::atolB)
                     .Rel(TunnellingDir::rtolB)) &&
         (static_cast<Direction>(a) == static_cast<Direction>(b));
}

bool operator<(const TunnellingDir &a, const TunnellingDir &b) {
  if (a == b)
    return false;
  if (a.B == Utilities::Approx(b.B)
                 .Abs(TunnellingDir::atolB)
                 .Rel(TunnellingDir::rtolB))
    return static_cast<Direction>(a) < static_cast<Direction>(b);
  return a.B < b.B;
}

} // namespace Fieldspace
} // namespace EVADE
