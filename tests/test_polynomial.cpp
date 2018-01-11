#include "catch.hpp"
#include "EVADE/Polynomial.hpp"

TEST_CASE("Setting Polynomial variables to zero", "[unit][polynomial]") {
  Polynomial test;

  test[{ 2, 0, 1 }] = 1.;

  SECTION("TermIsZero condition") {
    for (unsigned x : (*test.begin()).first) {
      WARN(x);
    }
    REQUIRE(TermIsZero(*test.begin(), { true, false, false }));
    REQUIRE_FALSE(TermIsZero(*test.begin(), { false, true, false }));
    REQUIRE(TermIsZero(*test.begin(), { false, false, true }));
  }

  test[{ 1, 1, 1 }] = -2.;
  test[{ 0, 2, 0 }] = -1.;
  test[{ 0, 0, 1 }] = 4.;
  SECTION("Setting term to zero") {
    Polynomial test2{
      test
    };

    test2.SetVariablesToZero({ true, false, false });
    REQUIRE(test2.size() == 2);
    REQUIRE(test2.at({ 0, 2, 0 }) == CatchApprox(-1.));
    REQUIRE(test2.at({ 0, 0, 1 }) == CatchApprox(4.));

    test2 = test;
    test2.SetVariablesToZero({ true, false, true });
    REQUIRE(test2.size() == 1);
    REQUIRE(test2.at({ 0, 2, 0 }) == CatchApprox(-1.));

    test2 = test;
    test2.SetVariablesToZero({ true, true, true });
    REQUIRE(test2.size() == 0);
  }
}
