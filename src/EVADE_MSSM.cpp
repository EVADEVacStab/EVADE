#include "EVADE/StationarityConditions.hpp"
#include "EVADE/TunnelingCalculator.hpp"

#include "EVADE/ScalingPolicies/ScalingGeneric.hpp"
#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"
#include "EVADE/OptimizationPolicices/OptimizationNone.hpp"
#include "EVADE/BouncePolicies/BounceQuartic.hpp"

#include "EVADE/Models/MSSM.hpp"

#include "bin/cxxopts.hpp"

namespace {
using Model      = MSSM;
using StatConds  = StationarityConditions<Model, ScalingGeneric, SolverHom4ps2>;
using TunnelCalc = TunnelingCalculator<Model, OptimizationNone, BounceQuartic>;

void AddCommandLineOptions(cxxopts::Options& options) {
  options.add_options()
    ("hom4ps2", "HOM4PS2 path (required)", cxxopts::value<std::string>());
}



StatConds InitStatConds(cxxopts::ParseResult& cmdopts) {
  if (!cmdopts.count("hom4ps2")) {
    std::cerr << "HOM4PS2 path not given as a command line option." << std::endl;
    exit(1);
  }
  return StatConds(SolverHom4ps2(cmdopts["hom4ps2"].as<std::string>()));
}



TunnelCalc InitTunnelCalc(
    std::vector<double> parameters,
    cxxopts::ParseResult&) {
  return TunnelCalc(parameters);
}
}
