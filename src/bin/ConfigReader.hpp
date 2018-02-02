#ifndef EVADE_CONFIGREADER_H
#define EVADE_CONFIGREADER_H

#include "libconfig.h++"

#include <vector>
#include <string>

class ConfigReader {
  libconfig::Config cfg;
public:
  ConfigReader(const std::string& file);
  bool GetInputFile(std::string& input) const;
  bool GetOutputFile(std::string& output) const;
  bool GetFieldSets(std::vector<std::vector<std::string> >& fieldSets) const;
  bool GetHom4ps2Path(std::string& path) const;
};

#endif
