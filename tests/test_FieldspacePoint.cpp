#include "catch.hpp"

#include "EVADE/FieldspacePoint.hpp"

#include <cmath>

TEST_CASE("FieldspacePoints basic", "[basic]") {
  FieldspacePoint test({ 10., 20., 30., 40., 50. }, -1000);

  SECTION("getting values") {
    REQUIRE(test.size() == 5);
    REQUIRE(test.get_pot() == CatchApprox(-1000.));
    REQUIRE(test.get_fields()[0] == CatchApprox(10.));
  }
  SECTION("iterating") {
    std::size_t i = 0;
    for (auto x : test) {
      REQUIRE(std::isnormal(x));
      ++i;
    }
    REQUIRE(i == test.size());
  }
}

TEST_CASE("Comparisons based on potential values", "[CompPot]") {
  std::vector<double> testfields = { 10., 20., 30., 40., 50. };
  FieldspacePoint     test(testfields, -1000);

  SECTION("equal FPs are equal") {
    FieldspacePoint test2(test);

    REQUIRE(test == test2);
  }
  SECTION("slightly deeper FPs are still equal") {
    FieldspacePoint test2(testfields, -1010);

    REQUIRE(test == test2);
  }
  SECTION("way deeper FPs are deeper") {
    FieldspacePoint test2(testfields, -2e8);

    REQUIRE(test > test2);
    REQUIRE_FALSE(test == test2);
  }
  SECTION("reducing the tolerance makes slight differences relevant") {
    FieldspacePoint test2(testfields, -1010);

    FieldspacePoint::set_compEps(1e-5, 5.);
    REQUIRE(test > test2);
    REQUIRE_FALSE(test == test2);
  }
  SECTION("maximum relative tolerance makes any difference irrelevant") {
    FieldspacePoint test2(testfields, -1010);

    FieldspacePoint::set_compEps(2., 0.);
    REQUIRE(test2 == test);
    FieldspacePoint::set_compEps();
  }
}
#include <iostream>
TEST_CASE("Comparing field values", "[CompField]") {
  double          testpot = -1000;
  FieldspacePoint test({ 10., 20., 30., 40., 50. }, testpot);

  SECTION("sign flip ordering") {
    FieldspacePoint test2({ -10., 20., 30., 40., 50. }, testpot);

    REQUIRE(test < test2);
    REQUIRE_FALSE(test == test2);
  }
  SECTION("slightly different field value ignored") {
    FieldspacePoint test2({ 9.9, 20., 30., 40., 50. }, testpot);

    REQUIRE(test == test2);
  }
  SECTION("also works for elements other than the first") {
    FieldspacePoint test2({ 10., 20., 30., 40., 0. }, testpot);

    REQUIRE(test < test2);
    REQUIRE_FALSE(test == test2);
  }
  SECTION("lexicographical ordering, only first difference counts") {
    FieldspacePoint test2({ 10., 30., -20, -20, -20 }, testpot);
    FieldspacePoint test3({ 10., 20., -20, -20, -20 }, testpot);

    REQUIRE_FALSE(test == test2);
    REQUIRE_FALSE(test3 == test);
    REQUIRE_FALSE(test3 == test2);

    REQUIRE(test2 < test);
    REQUIRE(test < test3);
    REQUIRE(test2 < test3);
  }
  SECTION("changing the tolerances") {
    FieldspacePoint test2({ 9.9, 21., 40., 40., 50. }, testpot);

    REQUIRE(test > test2);
    REQUIRE_FALSE(test == test2);

    FieldspacePoint::set_compEps(1e-5, 100., 1e-3, 0.01);
    REQUIRE(test < test2);
    REQUIRE_FALSE(test2 == test);

    FieldspacePoint::set_compEps(1e-5, 100., 0.1, 0.01);
    REQUIRE(test > test2);
    REQUIRE_FALSE(test == test2);

    FieldspacePoint::set_compEps(1e-5, 100., 2., 0.01);
    REQUIRE(test == test2);

    FieldspacePoint::set_compEps();
  }
}
