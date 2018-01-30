#include "EVADE/StabilityOutput.hpp"

#include <algorithm>
#include <exception>

StabilityOutput::StabilityOutput(
  const std::string&       filepath,
  std::vector<std::string> fieldnames) :
  file_{filepath} {
  if (file_.fail()) {
    throw std::runtime_error("ParameterReader cannot open the output file " + filepath);
  }
  file_ << "index\tinit_V";
  for (const auto& x : fieldnames) {
    file_ << "\tinit_" << x;
  }
  file_ << "\tfast_B\tfast_V";
  for (const auto& x : fieldnames) {
    file_ << "\tfast_" << x;
  }
  file_ << "\tdeep_B\tdeep_V";
  for (const auto& x : fieldnames) {
    file_ << "\tdeep_" << x;
  }
  file_ << std::endl;
}



void StabilityOutput::Write(
    const std::string&           pointID,
    std::vector<FieldspacePoint> results) {
  file_ << pointID << "\t"
        << GetInitial(results).ToString(false, false, 6, "\t") << "\t"
        << GetFastest(results).ToString(false, true, 6, "\t") << "\t"
        << GetDeepest(results).ToString(false, true, 6, "\t") << std::endl;
}



const FieldspacePoint& GetFastest(const std::vector<FieldspacePoint>& points) {
  return *std::min_element(points.begin(), points.end());
}



const FieldspacePoint& GetDeepest(const std::vector<FieldspacePoint>& points) {
  auto lessNoBounce = [](FieldspacePoint a, FieldspacePoint b) {
                        a.SetBounce(-1.);
                        b.SetBounce(-1.);
                        return a < b;
                      };

  return *std::min_element(points.begin(), points.end(), lessNoBounce);
}



const FieldspacePoint& GetInitial(const std::vector<FieldspacePoint>& points) {
  auto isInitial = [](const FieldspacePoint x) {
                     return x.GetBounce() < -1.5 && x.GetBounce() > -2.5;
                   };

  auto it = std::find_if(points.begin(), points.end(), isInitial);

  if (it == points.end()) {
    static FieldspacePoint dummy_(std::vector<double>(points[0].size(), 0.), 0., -1.);
    return dummy_;
  } else {
    return *it;
  }
}
