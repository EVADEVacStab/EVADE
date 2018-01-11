#include "catch.hpp"

#include "EVADE/StationarityConditions.hpp"

#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/ScalingPolicies/ScalingNone.hpp"

#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"

#include "EVADE/Models/ModelDummy.hpp"

#include "testconfig.h"

#include <cmath>
#include <set>

TEST_CASE("Dummy no scaling", "[DummyNoScale]") {
#ifdef HOM4PS2DIR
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
#endif
#ifndef HOM4PS2DIR
  WARN("No default HOM4PS2 discovered, that can be used for testing. Specify the HOM4PS2_DEFAULT_DIR cmake option.");
  REQUIRE(true);
#endif
}

TEST_CASE("Dummy generic scaling", "[DummyGenScale]") {
#ifdef HOM4PS2DIR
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
#endif
#ifndef HOM4PS2DIR
  WARN("No default HOM4PS2 discovered, that can be used for testing. Specify the HOM4PS2_DEFAULT_DIR cmake option.");
  REQUIRE(true);
#endif
}
