#include "Reader.hpp"

#include <iterator>
#include <sstream>
#include <string>

PointReader::PointReader(const std::string& filepath) :
  file_{
        filepath, std::ifstream::in
        }
{}

PointReader::PointReader(std::string&& filepath) :
  file_{
        filepath, std::ifstream::in
        }
{}

PointReader::~PointReader() {
  file_.close();
}



bool PointReader::GetPoint(std::vector<double>& point) {
  std::string line;
  std::getline(file_, line);
  std::istringstream iss{
    line
  };
  std::vector<double> result{
    std::istream_iterator<std::string>(iss),
    std::istream_iterator<std::string>()
  };
  std::swap(result, point);
  return true;
}
