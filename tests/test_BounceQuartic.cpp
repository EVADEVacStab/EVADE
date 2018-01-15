#include "catch.hpp"

#include "EVADE/BouncePolicies/BounceQuartic.hpp"
#include "EVADE/Models/ModelDummy.hpp"



TEST_CASE("Quartic bounce on ModelDummy", "[unit][bounce][quarticbounce]") {
  BounceQuartic<ModelDummy> test{{}
  };
  REQUIRE(test({}) == CatchApprox(990.884));
}
