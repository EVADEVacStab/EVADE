#include "ConfigReader.hpp"
#include "ParameterReader.hpp"
#include "StabilityOutput.hpp"
#include "ProgressBar.hpp"

#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnelingCalculator.hpp"

#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/SolverPolicies/SolverBertini.hpp"
#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"

#include "EVADE/Models/MSSM.hpp"


#include <iostream>
#include <algorithm>


int main(
    int  argc,
    char *argv[]) try {
  using Model      = MSSM;
  using StatConds  = StationarityConditions<Model, ScalingGeneric, SolverBertini>;
  using TunnelCalc = TunnelingCalculator<Model, OptimizationNone, BounceQuartic>;



  if ((argc != 2) ||
      (static_cast<std::string>("-h").compare(argv[1]) == 0) ||
      (static_cast<std::string>("--help").compare(argv[1]) == 0)) {
    std::cerr << "Usage: \n" << argv[0] << " path_to_cfg_file\n";
    return(EXIT_FAILURE);
  }

  ConfigReader cfg(argv[1]);
  std::string  input, output, bertiniPath;
  int          nThreads;
  std::vector<std::vector<std::string> > fieldSets;

  if (!cfg.GetInputFile(input) ||
      !cfg.GetOutputFile(output) ||
      !cfg.GetFieldSets(fieldSets) ||
      !cfg.GetBertiniThreads(nThreads) ||
      !cfg.GetBertiniPath(bertiniPath)) {
    return(EXIT_FAILURE);
  }


  auto reader = ParameterReader(
    input,
    Model::ParameterNames().size()
    );



  auto writer = StabilityOutput(
    output,
    Model::FieldNames()
    );



  StatConds statconds(SolverBertini(bertiniPath, nThreads));

  std::vector<double> pars;
  std::string         pointID;

  std::cout << "Starting EVADE run in the MSSM using Bertini.\n";
  std::cout << "-----------------------\n";
  std::cout << "Solving stationarity conditions for field sets:\n";
  for (const auto& fieldSet: fieldSets) {
    std::cout << "[ ";
    for (const auto& field:fieldSet) {
      std::cout << field << " ";
    }
    std::cout << " ]\n";
  }

  ProgressBar pBar(reader.NPoints());
  while (reader.GetPoint(pointID, pars)) {
    ++pBar;
    std::vector<FieldspacePoint> result;
    for (const auto& fieldSet: fieldSets) {
      auto tempRes = statconds.SolveForFields(pars, fieldSet);
      result.insert(result.end(), tempRes.begin(), tempRes.end());
    }
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    auto tunnel = TunnelCalc(pars);
    for (auto& x : result) {
      tunnel.CalculateBounce(x);
    }
    writer.Write(pointID, result);
  }
}



catch (std::exception& ex) {
  std::cerr << ex.what() << "\n";
  return(EXIT_FAILURE);
}
