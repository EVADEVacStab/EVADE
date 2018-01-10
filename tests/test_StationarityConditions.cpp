#include "catch.hpp"

#include "src/StationarityConditions.hpp"

#include "src/ScalingPolicies/ScalingGeneric.hpp"
#include "src/ScalingPolicies/ScalingNone.hpp"

#include "src/SolverPolicies/SolverHom4ps2.hpp"

#include "src/Models/ModelDummy.hpp"

#include "test_SolverHom4ps2.h"

#include <cmath>
#include <set>

TEST_CASE("Dummy no scaling", "[DummyNoScale]") {
  auto statconds = StationarityConditions<ModelDummy, ScalingNone, SolverHom4ps2>
                     (SolverHom4ps2(HOM4PS2DIR));

  auto   result = statconds.SolveForFields({}, { "x1", "x2" });
  size_t nsol   = result.size();

  SECTION("checking contained fieldspace points") {
    result.emplace(std::vector<double> { 4., 2. }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { std::sqrt(2.), std::sqrt(2.) }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { -std::sqrt(2.), -std::sqrt(2.) }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { -4., -2. }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { 1., 1. }, 0.);
    REQUIRE(nsol == result.size() - 1);
  }
}

TEST_CASE("Dummy generic scaling", "[DummyGenScale]") {
  auto statconds = StationarityConditions<ModelDummy, ScalingGeneric, SolverHom4ps2>
                     (SolverHom4ps2(HOM4PS2DIR));

  auto   result = statconds.SolveForFields({}, { "x1", "x2" });
  size_t nsol   = result.size();

  SECTION("checking contained fieldspace points") {
    result.emplace(std::vector<double> { 4., 2. }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { std::sqrt(2.), std::sqrt(2.) }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { -std::sqrt(2.), -std::sqrt(2.) }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { -4., -2. }, -1000.);
    REQUIRE(nsol == result.size());
    result.emplace(std::vector<double> { 1., 1. }, 0.);
    REQUIRE(nsol == result.size() - 1);
  }
}
