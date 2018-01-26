#include "catch.hpp"

#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnelingCalculator.hpp"

#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/ScalingPolicies/ScalingNone.hpp"

#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"

#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"


#include "EVADE/Models/MSSM.hpp"

#include "testconfig.h"

#include <cmath>
#include <set>



TEST_CASE("MSSM full calculation", "[functional][mssm][hom4ps2][gscaling][wip]") {
#ifdef HOM4PS2DIR
  auto statconds = StationarityConditions<MSSM, ScalingGeneric, SolverHom4ps2>
                     (SolverHom4ps2(HOM4PS2DIR));
  std::vector<double> testpars{
    0.36151919899999996,   // GAUGE_1
    0.63675145,            // GAUGE_2
    1.04060771,            // GAUGE_3
    7155.0,                // HMIX_1
    246.21845810181637,    // HMIX_3
    863041.0,              // HMIX_4
    1.5232132235179132,    // HMIX_10
    0.8309101757104086,    // YU_3_3
    0.2319447148681335,    // YD_3_3
    -50328892.06354008,    // MSOFT_21
    -51196116.93645992,    // MSOFT_22
    8743849.0,             // MSQ2_3_3
    8743849.0,             // MSU2_3_3
    8743849.0,             // MSD2_3_3
    3438.306307089671,     // TU_3_3
    1349.148564788819      // TD_3_3
  };

  auto   result = statconds.SolveForFields(testpars, { "vhur0", "vhdr0", "vulr3", "vurr3", "vdlr3", "vdrr3" });
  size_t nsol   = result.size();


  TunnelingCalculator<MSSM, OptimizationNone, BounceQuartic> test(testpars);
  auto bounces = test.CalculateTunneling(result);
  auto resIt   = result.begin();
  for (size_t i = 0; i < bounces.size(); ++i) {
    WARN(bounces[i]);
    WARN(*(resIt++));
  }
#endif
#ifndef HOM4PS2DIR
  WARN("No default HOM4PS2 discovered, that can be used for testing. Specify the HOM4PS2_DEFAULT_DIR cmake option.");
  REQUIRE(true);
#endif
}
