#ifndef SOLVERPOLICIES_HOM4PS2_H
#define SOLVERPOLICIES_HOM4PS2_H

#include <vector>
#include "src/Polynomial.hpp"

class Hom4ps2 {
public:
  enum class HomType
  {
    polyhedral = 1, linear = 2
  };

  std::vector<std::vector<double> > Call(const std::vector<Polynomial>&  equations,
                                         const std::vector<std::string>& varnames);

  explicit Hom4ps2(std::string path,
                   HomType     homtype = HomType::linear);

private:
  void WriteInput(const std::vector<Polynomial>&  equations,
                  const std::vector<std::string>& varnames);

  int Run();

  std::vector<std::vector<double> > ReadResult(const std::vector<std::string>& varnames);

  const std::string path_;

  const HomType homtype_;
};

#endif
