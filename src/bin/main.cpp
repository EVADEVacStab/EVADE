#include "cxxopts.hpp"

#include MAINCONF


#include "ParameterReader.hpp"
#include "StabilityOutput.hpp"

namespace {
std::vector<std::string> SplitStringOnWhitespace(const std::string& s) {
  std::istringstream ss(s);
  return std::vector<std::string> (
    std::istream_iterator<std::string>(ss),
    std::istream_iterator<std::string>()
    );
}
}


int main(
    int  argc,
    char *argv[]) {
  cxxopts::Options options(argv[0], "Runs EVADE for the MSSM");
  std::string      input;
  std::string      output;
  std::vector<std::vector<std::string> > fieldSets;

  options.add_options()
    ("i,input", "Input file (required)", cxxopts::value(input))
    ("o,output", "Output file (required)", cxxopts::value(output))
    ("fieldset", "Set of non-zero fields to consider. Can be called multiple times.",
    cxxopts::value<std::vector<std::string> >())
    ("h,help", "Print help");

  ::AddCommandLineOptions(options);

  auto cmdopts = options.parse(argc, argv);
  if (cmdopts.count("help")) {
    std::cerr << options.help() << std::endl;

    exit(0);
  }
  if (!cmdopts.count("input") || !cmdopts.count("output")) {
    std::cerr << "Invalid arguments! Check " << argv[0] << " -h" << std::endl;
    exit(1);
  }

  if (cmdopts.count("fieldset") > 0) {
    auto validNames = ::Model::FieldNames();
    for (const auto& fieldset : cmdopts["fieldset"].as<std::vector<std::string> >()) {
      fieldSets.emplace_back(SplitStringOnWhitespace(fieldset));
      for (const auto& field: fieldSets.back()) {
        if (std::find(validNames.begin(), validNames.end(), field) == validNames.end()) {
          std::cerr << "Invalid field name " + field + ". The valid field names for the current model are:" << std::endl;
          for (const auto& name : validNames) {
            std::cerr << name << " ";
          }
          std::cerr << std::endl;
          exit(1);
        }
      }
    }
  }
  auto reader = ParameterReader(
    input,
    ::Model::ParameterNames().size()
    );


  auto writer = StabilityOutput(
    output,
    ::Model::FieldNames()
    );

  auto statconds = ::InitStatConds(cmdopts);


  std::vector<double> pars;
  std::string         pointID;

  while (reader.GetPoint(pointID, pars)) {
    std::vector<FieldspacePoint> result;
    for (const auto& fieldSet: fieldSets) {
      auto tempRes = statconds.SolveForFields(pars, fieldSet);
      result.insert(result.end(), tempRes.begin(), tempRes.end());
    }
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    auto tunnel = ::InitTunnelCalc(pars, cmdopts);
    for (auto& x : result) {
      tunnel.CalculateBounce(x);
    }
    writer.Write(pointID, result);
  }
}
