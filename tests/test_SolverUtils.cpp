#include "EVADE/Utilities/SolverUtils.hpp"
#include "catch.hpp"

TEST_CASE("RemoveDoubleSlashes", "[unit][util]") {
  using EVADE::Utilities::RemoveDoubleSlashes;

  std::string test("/test/foo//bar////foo/");
  std::string result("/test/foo/bar/foo/");

  REQUIRE(RemoveDoubleSlashes(result) == result);
  REQUIRE(RemoveDoubleSlashes(test) == result);
}

TEST_CASE("IsReal","[unit][util]") {
  using EVADE::Utilities::IsReal;

  REQUIRE(IsReal({1,0}));
  REQUIRE_FALSE(IsReal({0,1}));

  REQUIRE(IsReal({0,1e-10}));
  REQUIRE_FALSE(IsReal({0,1e-4}));

  REQUIRE(IsReal({1000,1e-5}));
  REQUIRE_FALSE(IsReal({100,1e-2}));


}
