#include "catch.hpp"

#include "EVADE/TunnelingCalculator.hpp"
#include "EVADE/Models/ModelDummy.hpp"
#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"
#include "EVADE/FieldspacePoint.hpp"

TEST_CASE("Calculate tunneling for Dummy", "[unit][tunneling]") {
  TunnelingCalculator<ModelDummy, OptimizationNone, BounceQuartic> test({});
  FieldspacePoint testpoint({ 1., 0. }, -10);
  FieldspacePoint testpoint2({ 100., 2. }, -10000);


  REQUIRE(test.CalculateBounce(testpoint) == CatchApprox(990.884));
  REQUIRE(test.CalculateBounce(testpoint2) == CatchApprox(990.884));
}
