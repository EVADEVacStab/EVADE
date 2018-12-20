#include "ConfigReader.hpp"
#include "EVADE/BouncePolicies/Quartic.hpp"
#include "EVADE/Models/CDN2HDM.hpp"
#include "EVADE/OptimizationPolicices/Unoptimized.hpp"
#include "EVADE/ScalingPolicies/Generic.hpp"
#include "EVADE/SolverPolicies/Hom4ps2.hpp"
#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnellingCalculator.hpp"
#include "ParameterReader.hpp"
#include "ProgressBar.hpp"
#include "StabilityOutput.hpp"

#include <algorithm>
#include <iostream>

using namespace EVADE;

int main(int argc, char *argv[]) try {
  using Model = Models::CDN2HDM;
  using StatConds =
      StationarityConditions<Model, Scaling::Generic, Solver::Hom4ps2>;
  using TunnelCalc =
      TunnellingCalculator<Model, Optimization::Unoptimized, Bounce::Quartic>;

  if ((argc != 2) || (static_cast<std::string>("-h").compare(argv[1]) == 0) ||
      (static_cast<std::string>("--help").compare(argv[1]) == 0)) {
    std::cerr << "Usage: \n" << argv[0] << " path_to_cfg_file\n";
    return (EXIT_FAILURE);
  }

  ConfigReader cfg(argv[1]);
  std::string input, output, hom4ps2Path;
  std::vector<std::vector<std::string>> fieldSets;
  OutputType outType;

  if (!cfg.GetInputFile(input) || !cfg.GetOutputFile(output) ||
      !cfg.GetFieldSets(fieldSets) || !cfg.GetOutputType(outType)) {
    return (EXIT_FAILURE);
  }

  if (!cfg.GetHom4ps2Path(hom4ps2Path))
    hom4ps2Path = "/tmp/";

  auto reader = ParameterReader(input, Model::ParameterNames());

  auto writer = StabilityOutput(output, outType, Model::FieldNames());

  auto statconds = StatConds(Solver::Hom4ps2(hom4ps2Path));

  std::vector<double> pars;
  std::string pointID;

  std::cout << "Starting EVADE run in the CDN2HDM using HOM4PS2.\n";
  std::cout << "-----------------------\n";
  std::cout << "Solving stationarity conditions for field sets:\n";
  for (const auto &fieldSet : fieldSets) {
    std::cout << "[ ";
    for (const auto &field : fieldSet) {
      std::cout << field << " ";
    }
    std::cout << " ]\n";
  }

  ProgressBar pBar(reader.NPoints());
  while (reader.GetPoint(pointID, pars)) {
    ++pBar;
    std::vector<FieldspacePoint> result;
    for (const auto &fieldSet : fieldSets) {
      auto tempRes = statconds.SolveForFields(pars, fieldSet);
      result.insert(result.end(), tempRes.begin(), tempRes.end());
    }
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    auto tunnel = TunnelCalc(pars);
    for (auto &x : result) {
      tunnel.CalculateBounce(x);
    }
    writer.Write(pointID, result);
  }
}

catch (std::exception &ex) {
  std::cerr << ex.what() << "\n";
  return (EXIT_FAILURE);
}
