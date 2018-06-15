#include "EVADE/Utilities/SolverUtils.hpp"
#include "catch.hpp"

TEST_CASE("RemoveDoubleSlashes", "[unit][util]") {
  using EVADE::Utilities::RemoveDoubleSlashes;

  std::string test("/test/foo//bar////foo/");
  std::string result("/test/foo/bar/foo/");

  REQUIRE(RemoveDoubleSlashes(result) == result);
  REQUIRE(RemoveDoubleSlashes(test) == result);
}
