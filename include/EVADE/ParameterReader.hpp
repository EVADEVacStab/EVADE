#ifndef EVADE_PARAMETERREADER_H
#define EVADE_PARAMETERREADER_H

#include <string>
#include <vector>
#include <fstream>

class ParameterReader {
  std::ifstream file_;
  std::vector<size_t> columns_;

public:
  explicit ParameterReader(const std::string& filepath,
                           size_t             nParams);
  explicit ParameterReader(const std::string&  filepath,
                           std::vector<size_t> columns);
  // explicit ParameterReader(const std::string&       filepath,
  //                          std::vector<std::string> columnNames);

  bool GetPoint(std::string&         pointID,
                std::vector<double>& parameters);
};


#endif
