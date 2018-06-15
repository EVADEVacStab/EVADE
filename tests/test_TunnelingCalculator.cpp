#include "EVADE/BouncePolicies/Quartic.hpp"
#include "EVADE/FieldspacePoint.hpp"
#include "EVADE/Models/Dummy.hpp"
#include "EVADE/Models/MSSM.hpp"
#include "EVADE/OptimizationPolicices/Unoptimized.hpp"
#include "EVADE/TunnelingCalculator.hpp"
#include "catch.hpp"

using namespace EVADE;

TEST_CASE("Calculate tunneling for Dummy", "[unit][tunneling]") {
  TunnelingCalculator<Models::Dummy, Optimization::Unoptimized, Bounce::Quartic>
      test({});

  std::vector<FieldspacePoint> testpoints{
      FieldspacePoint(
          Models::Dummy::InitialVacuum({}),
          Models::Dummy::V({}, Models::Dummy::InitialVacuum({}))), // initial
      FieldspacePoint({1., 0.}, -1000),                            // degenerate
      FieldspacePoint({100., 2.}, -10000), // deeper and valid
      FieldspacePoint({-100., 2.}, 100)    // not deeper
  };

  for (auto &x : testpoints) {
    test.CalculateBounce(x);
  }
  INFO(Models::Dummy::V({}, Models::Dummy::InitialVacuum({})));

  REQUIRE(testpoints[0].GetBounce() ==
          CatchApprox(static_cast<double>(BounceCodes::initial)));
  REQUIRE(testpoints[1].GetBounce() ==
          CatchApprox(static_cast<double>(BounceCodes::initDegenerate)));
  REQUIRE(testpoints[2].GetBounce() == CatchApprox(990.884));
  REQUIRE(testpoints[3].GetBounce() ==
          CatchApprox(static_cast<double>(BounceCodes::notDeeper)));
}

TEST_CASE("Calculate tunneling MSSM", "[unit][tunneling][MSSM]") {
  std::vector<double> testpars{
      0.36151919899999996, // GAUGE_1
      0.63675145,          // GAUGE_2
      1.04060771,          // GAUGE_3
      -7155.0,             // HMIX_1
      246.21845810181637,  // HMIX_3
      863041.0,            // HMIX_4
      1.5232132235179132,  // HMIX_10
      0.8309101757104086,  // YU_3_3
      0.2319447148681335,  // YD_3_3
      0,                   // YE_3_3
      -50328892.06354008,  // MSOFT_21
      -51196116.93645992,  // MSOFT_22
      8743849.0,           // MSQ2_3_3
      8743849.0,           // MSU2_3_3
      8743849.0,           // MSD2_3_3
      8743849.0,           // MSL2_3_3
      8743849.0,           // MSE2_3_3
      3438.306307089671,   // TU_3_3
      1349.148564788819,   // TD_3_3
      0.,                  // TE_3_3
  };
  TunnelingCalculator<Models::MSSM, Optimization::Unoptimized, Bounce::Quartic>
      test(testpars);
  FieldspacePoint testpoint1({36873.5, 0, 41169.1,  0, 0, 0, 0, 0, 0, 0, 0, 0,
                              25374.8, 0, -25962.2, 0, 0, 0, 0, 0, 0, 0},
                             -1.03793e+16);
  FieldspacePoint testpoint2({36873.5,  0, 41169.1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              -25374.8, 0, 25962.2, 0, 0, 0, 0, 0, 0, 0},
                             -1.03793e+16);

  test.CalculateBounce(testpoint1);
  test.CalculateBounce(testpoint2);

  REQUIRE(testpoint1.GetBounce() == CatchApprox(3291.9397));
  REQUIRE(testpoint2.GetBounce() == CatchApprox(3291.9397));
}
