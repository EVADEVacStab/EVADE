#include "StabilityOutput.hpp"

#include "EVADE/FieldspacePoint.hpp"

#include <algorithm>
#include <stdexcept>

StabilityOutput::StabilityOutput(const std::string &filepath, OutputType type,
                                 const std::vector<std::string> &fieldnames)
    : file_{filepath}, type_{type} {
  if (file_.fail()) {
    throw std::runtime_error("StabilityOutput cannot open the output file " +
                             filepath);
  }
  switch (type_) {
  case OutputType::stability:
    HeaderStability(fieldnames);
    break;
  case OutputType::vevs:
    HeaderVevs(fieldnames);
    break;
  default:
    throw std::runtime_error("Invalid output type requested.");
  }
}

void StabilityOutput::Write(
    const std::string &pointID,
    const std::vector<EVADE::FieldspacePoint> &results) {
  switch (type_) {
  case OutputType::stability:
    WriteStability(pointID, results);
    break;
  case OutputType::vevs:
    WriteVevs(pointID, results);
    break;
  default:
    throw std::runtime_error("Invalid output type requested.");
  }
}

void StabilityOutput::HeaderStability(
    const std::vector<std::string> &fieldnames) {
  file_ << "index\tstat_nTot\tstat_nDeep\tstat_nDeg\tstat_nUnbounded";
  file_ << "\tinit_V";
  for (const auto &x : fieldnames) {
    file_ << "\tinit_" << x;
  }

  file_ << "\tfast_B\tfast_V";
  for (const auto &x : fieldnames) {
    file_ << "\tfast_" << x;
  }

  file_ << "\tdeep_B\tdeep_V";
  for (const auto &x : fieldnames) {
    file_ << "\tdeep_" << x;
  }
  file_ << std::endl;
}

void StabilityOutput::WriteStability(
    const std::string &pointID,
    const std::vector<EVADE::FieldspacePoint> &results) {
  file_ << pointID << "\t";
  for (size_t x : CountStatistics(results)) {
    file_ << x << "\t";
  }

  file_ << GetInitial(results).ToString(false, false, 6, "\t") << "\t"
        << GetFastest(results).ToString(false, true, 6, "\t") << "\t"
        << GetDeepest(results).ToString(false, true, 6, "\t") << "\n";
}

void StabilityOutput::HeaderVevs(const std::vector<std::string> &fieldnames) {
  file_ << "index\tB\tV";
  for (const auto &x : fieldnames) {
    file_ << "\t" << x;
  }
  file_ << std::endl;
}

void StabilityOutput::WriteVevs(
    const std::string &pointID,
    const std::vector<EVADE::FieldspacePoint> &results) {
  for (const auto &v : results) {
    file_ << pointID << "\t" << v.ToString(false, true, 6, "\t") << "\n";
  }
  std::flush(file_);
}

const EVADE::FieldspacePoint &
GetFastest(const std::vector<EVADE::FieldspacePoint> &points) {
  return *std::min_element(points.begin(), points.end());
}

const EVADE::FieldspacePoint &
GetDeepest(const std::vector<EVADE::FieldspacePoint> &points) {
  using EVADE::BounceCode;
  using EVADE::FieldspacePoint;

  auto lessNoBounce = [](FieldspacePoint a, FieldspacePoint b) {
    a.SetBounce(BounceCode::uncalculated);
    b.SetBounce(BounceCode::uncalculated);
    return a < b;
  };

  return *std::min_element(points.begin(), points.end(), lessNoBounce);
}

const EVADE::FieldspacePoint &
GetInitial(const std::vector<EVADE::FieldspacePoint> &points) {
  using EVADE::BounceCode;
  using EVADE::FieldspacePoint;

  auto isInitial = [](const FieldspacePoint &x) {
    return static_cast<BounceCode>(x.GetBounce()) == BounceCode::initial;
  };

  auto it = std::find_if(points.begin(), points.end(), isInitial);

  if (it == points.end()) {
    static FieldspacePoint dummy_(std::vector<double>(points[0].size(), 0.), 0.,
                                  -1.);
    return dummy_;
  } else {
    return *it;
  }
}

std::vector<size_t>
CountStatistics(const std::vector<EVADE::FieldspacePoint> &points) {
  using EVADE::BounceCode;
  using EVADE::FieldspacePoint;

  auto isInitialOrDegenerate = [](const FieldspacePoint &x) {
    double b = x.GetBounce();
    if (b > 0)
      return false;
    return (static_cast<BounceCode>(b) == BounceCode::initial) ||
           (static_cast<BounceCode>(b) == BounceCode::initDegenerate);
  };
  size_t nDegenerate =
      std::count_if(points.begin(), points.end(), isInitialOrDegenerate);

  auto isTunnelTarget = [](const FieldspacePoint &x) {
    return x.GetBounce() >= 0.;
  };
  size_t nDeep = std::count_if(points.begin(), points.end(), isTunnelTarget);

  size_t nTot = points.size();

  auto isUnbounded = [](const FieldspacePoint &x) {
    return static_cast<BounceCode>(x.GetBounce()) == BounceCode::unbounded;
  };

  size_t nUnbounded = std::count_if(points.begin(), points.end(), isUnbounded);

  return {nTot, nDeep, nDegenerate, nUnbounded};
}
