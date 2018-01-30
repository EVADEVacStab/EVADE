#ifndef EVADE_STABILITYOUTPUT_H
#define EVADE_STABILITYOUTPUT_H

#include <string>
#include <vector>
#include <fstream>

#include "EVADE/FieldspacePoint.hpp"


class StabilityOutput {
  std::ofstream file_;

public:
  StabilityOutput(
    const std::string&       filepath,
    std::vector<std::string> fieldnames = {});

  void Write(const std::string&           pointID,
             std::vector<FieldspacePoint> results);
};

const FieldspacePoint& GetDeepest(const std::vector<FieldspacePoint>& points);
const FieldspacePoint& GetFastest(const std::vector<FieldspacePoint>& points);
const FieldspacePoint& GetInitial(const std::vector<FieldspacePoint>& points);


#endif
