#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnelingCalculator.hpp"
#include "EVADE/ParameterReader.hpp"
#include "EVADE/StabilityOutput.hpp"


#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"
#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"

#include "EVADE/Models/MSSM.hpp"

#include "../tools/cxxopts/include/cxxopts.hpp"

int main(
    int  argc,
    char *argv[]) {
  cxxopts::Options options(argv[0], "Runs EVADE for the MSSM");
  options.add_options()
    ("hom4ps2", "HOM4PS2 path (required)", cxxopts::value<std::string>())
    ("i,input", "Input file (required)", cxxopts::value<std::string>())
    ("o,output", "Output file (required)", cxxopts::value<std::string>())
    ("h,help", "Print help");

  auto cmdopts = options.parse(argc, argv);
  if (cmdopts.count("help")) {
    std::cout << options.help() << std::endl;
    exit(0);
  }
  if (!cmdopts.count("hom4ps2") || !cmdopts.count("input") || !cmdopts.count("output")) {
    std::cout << "Invalid arguments! Check " << argv[0] << " -h" << std::endl;
    exit(1);
  }

  auto reader = ParameterReader(
    cmdopts["input"].as<std::string>(),
    MSSM::ParameterNames().size()
    );


  auto writer = StabilityOutput(
    cmdopts["output"].as<std::string>(),
    MSSM::FieldNames()
    );

  auto statconds = StationarityConditions<MSSM, ScalingGeneric, SolverHom4ps2> (
    SolverHom4ps2(cmdopts["hom4ps2"].as<std::string>())
    );


  std::vector<double> pars;
  std::string         pointID;
  //
  while (reader.GetPoint(pointID, pars)) {
    auto result = statconds.SolveForFields(pars, { "vhur0", "vhdr0", "vulr3", "vurr3", "vdlr3", "vdrr3" });
    TunnelingCalculator<MSSM, OptimizationNone, BounceQuartic> test(pars);
    for (auto& x : result) {
      test.CalculateBounce(x);
    }
    writer.Write(pointID, result);
  }
}
