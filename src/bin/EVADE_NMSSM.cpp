#include "ConfigReader.hpp"
#include "ParameterReader.hpp"
#include "StabilityOutput.hpp"

#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnelingCalculator.hpp"

#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"
#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"

#include "EVADE/Models/NMSSM.hpp"


#include <iostream>
#include <algorithm>


int main(
    int  argc,
    char *argv[]) try {
  using Model      = NMSSM;
  using StatConds  = StationarityConditions<Model, ScalingGeneric, SolverHom4ps2>;
  using TunnelCalc = TunnelingCalculator<Model, OptimizationNone, BounceQuartic>;



  if ((argc != 2) ||
      (static_cast<std::string>("-h").compare(argv[1]) == 0) ||
      (static_cast<std::string>("--help").compare(argv[1]) == 0)) {
    std::cerr << "Usage: \n" << argv[0] << " path_to_cfg_file\n";
    return(EXIT_FAILURE);
  }

  ConfigReader cfg(argv[1]);
  std::string  input, output, hom4ps2Path;
  std::vector<std::vector<std::string> > fieldSets;

  if (!cfg.GetInputFile(input) ||
      !cfg.GetOutputFile(output) ||
      !cfg.GetFieldSets(fieldSets) ||
      !cfg.GetHom4ps2Path(hom4ps2Path)) {
    return(EXIT_FAILURE);
  }


  auto reader = ParameterReader(
    input,
    Model::ParameterNames()
    );



  auto writer = StabilityOutput(
    output,
    Model::FieldNames()
    );



  auto statconds = StatConds(SolverHom4ps2(hom4ps2Path));


  std::vector<double> pars;
  std::string         pointID;

  std::cout << "Starting EVADE run in the NMSSM using HOM4PS2.\n";
  std::cout << "-----------------------\n";

  while (reader.GetPoint(pointID, pars)) {
    std::cout << "Running point: " << pointID << "\n";
    std::vector<FieldspacePoint> result;
    for (const auto& fieldSet: fieldSets) {
      std::cout << "Solving stationarity conditions for field set [ ";
      for (const auto& field:fieldSet) {
        std::cout << field << " ";
      }
      std::cout << " ] ...\n";
      auto tempRes = statconds.SolveForFields(pars, fieldSet);
      result.insert(result.end(), tempRes.begin(), tempRes.end());
    }
    std::cout << "Calculating bounce actions...\n";
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    auto tunnel = TunnelCalc(pars);
    for (auto& x : result) {
      tunnel.CalculateBounce(x);
    }
    writer.Write(pointID, result);
    std::cout << "-----------------------\n";
  }
}



catch (std::exception& ex) {
  std::cerr << ex.what() << "\n";
  return(EXIT_FAILURE);
}
