#ifndef EVADE_POINTREADER_H
#define EVADE_POINTREADER_H

#include <string>
#include <vector>
#include <fstream>

class PointReader {
  std::ifstream file_;

public:
  explicit PointReader(const std::string& filepath);
  explicit PointReader(std::string&& filepath);
  ~PointReader();
  bool GetPoint(std::vector<double>& point);
};


#endif
