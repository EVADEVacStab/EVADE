#include "EVADE/Utilities/Polynomial.hpp"
#include "EVADE/config.h"
#include "catch.hpp"
#ifdef BERTINI_FOUND
#include "EVADE/SolverPolicies/Bertini.hpp"
#endif

#include <algorithm>
#include <cmath>

using namespace EVADE;

#ifdef BERTINI_FOUND
TEST_CASE("Bertini working", "[unit][bertini]") {
  Solver::Bertini solver;
  Utilities::Polynomial eq1;

  eq1[{2, 0}] = 1.;
  eq1[{1, 1}] = -2.;
  eq1[{0, 2}] = -1.;
  eq1[{0, 0}] = 4.;

  Utilities::Polynomial eq2;

  eq2[{2, 0}] = 1.;
  eq2[{1, 1}] = -3.;
  eq2[{0, 2}] = 2.;

  std::vector<std::string> varnames{"x1", "x2"};
  auto result = solver.Call({eq1, eq2}, varnames);

  std::sort(result.begin(), result.end());

  REQUIRE(result[0][0] == CatchApprox(-4.));
  REQUIRE(result[0][1] == CatchApprox(-2.));

  REQUIRE(result[1][0] == CatchApprox(-sqrt(2.)));
  REQUIRE(result[1][1] == CatchApprox(-sqrt(2.)));

  REQUIRE(result[2][0] == CatchApprox(sqrt(2.)));
  REQUIRE(result[2][1] == CatchApprox(sqrt(2.)));

  REQUIRE(result[3][0] == CatchApprox(4.));
  REQUIRE(result[3][1] == CatchApprox(2.));
}
#endif
