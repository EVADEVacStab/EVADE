#include "catch.hpp"

#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnelingCalculator.hpp"
#include "ParameterReader.hpp"
#include "StabilityOutput.hpp"


#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"
#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"

#include "EVADE/Models/MSSM.hpp"

#include "testconfig.h"

#include <algorithm>
#include <cmath>



TEST_CASE("MSSM full calculation", "[functional][mssm][hom4ps2][gscaling]") {
#ifdef HOM4PS2DIR
  auto statconds = StationarityConditions<MSSM, ScalingGeneric, SolverHom4ps2>
                     (SolverHom4ps2(HOM4PS2DIR));
  std::vector<double> testpars{
    0.36151919899999996,     // GAUGE_1
    0.63675145,              // GAUGE_2
    1.04060771,              // GAUGE_3
    7155.0,                  // HMIX_1
    246.21845810181637,      // HMIX_3
    863041.0,                // HMIX_4
    1.5232132235179132,      // HMIX_10
    0.8309101757104086,      // YU_3_3
    0.2319447148681335,      // YD_3_3
    0,                       // YE_3_3
    -50328892.06354008,      // MSOFT_21
    -51196116.93645992,      // MSOFT_22
    8743849.0,               // MSQ2_3_3
    8743849.0,               // MSU2_3_3
    8743849.0,               // MSD2_3_3
    8743849.0,               // MSL2_3_3
    8743849.0,               // MSE2_3_3
    3438.306307089671,       // TU_3_3
    1349.148564788819,       // TD_3_3
    0.,                      // TE_3_3
  };

  auto   result = statconds.SolveForFields(testpars, { "vhur0", "vhdr0", "vulr3", "vurr3", "vdlr3", "vdrr3" });
  size_t nsol   = result.size();


  TunnelingCalculator<MSSM, OptimizationNone, BounceQuartic> test(testpars);

  for (auto& x : result) {
    REQUIRE_NOTHROW(test.CalculateBounce(x));
  }
  result.erase(std::remove_if(result.begin(),
                              result.end(),
                              [](const FieldspacePoint& x) -> bool { return x.GetBounce() < 0; }),
               result.end());
  std::sort(result.begin(), result.end());
  REQUIRE(result.size() == 16);
  REQUIRE(result[0] == FieldspacePoint({ 5028.61, 0, 19818.1, 0, 0, 0, 0, 0, 12806.8, 0, -13592.6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                                       -3.31247e+15,
                                       249.155));
  REQUIRE(std::find(result.begin(),
                    result.end(),
                    FieldspacePoint({ 36873.5, 0, 41169.1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 25374.8, 0, -25962.2, 0, 0, 0, 0, 0, 0, 0 },
                                    -1.03793e+16,
                                    3291.94)) != result.end());
#endif
#ifndef HOM4PS2DIR
  WARN("No default HOM4PS2 discovered, that can be used for testing. Specify the HOM4PS2_DEFAULT_DIR cmake option.");
  REQUIRE(true);
#endif
}


TEST_CASE("MSSM full testpoints", "[functional][mssm][hom4ps2][gscaling][reader][writer]") {
#ifdef HOM4PS2DIR
  auto reader    = ParameterReader(TESTDIR + std::string("/testdata.in"), MSSM::ParameterNames().size());
  auto statconds = StationarityConditions<MSSM, ScalingGeneric, SolverHom4ps2>
                     (SolverHom4ps2(HOM4PS2DIR));
  auto                writer = StabilityOutput("test.out", MSSM::FieldNames());
  std::vector<double> testpars;
  std::string         pointID;

  while (reader.GetPoint(pointID, testpars)) {
    auto   result = statconds.SolveForFields(testpars, { "vhur0", "vhdr0", "vulr3", "vurr3", "vdlr3", "vdrr3" });
    size_t nsol   = result.size();
    {
      INFO("EW vacuum + trivial vacuum have to exist");
      REQUIRE(result.size() >= 2);
    }
    TunnelingCalculator<MSSM, OptimizationNone, BounceQuartic> test(testpars);
    {
      INFO("calculating bounce and writing result");
      for (auto& x : result) {
        REQUIRE_NOTHROW(test.CalculateBounce(x));
      }
      REQUIRE_NOTHROW(writer.Write(pointID, result));
    }
    WARN(pointID);
    result.erase(std::remove_if(result.begin(),
                                result.end(),
                                [](const FieldspacePoint& x) -> bool { return x.GetBounce() < 0; }),
                 result.end());
    std::sort(result.begin(), result.end());

    {
      INFO("checking validity of result");
      REQUIRE(result.size() > 0);
    }
  }
#endif
#ifndef HOM4PS2DIR
  WARN("No default HOM4PS2 discovered, that can be used for testing. Specify the HOM4PS2_DEFAULT_DIR cmake option.");
  REQUIRE(true);
#endif
}
