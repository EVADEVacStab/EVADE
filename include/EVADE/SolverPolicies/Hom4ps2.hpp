#pragma once
/** @file */
#include "EVADE/Utilities/Polynomial.hpp"
#include "EVADE/Utilities/TempDir.hpp"

#include <exception>
#include <vector>

namespace EVADE {
namespace Solver {
/**
 * SolverPolicy interfacing with the HOM4PS2 homotopy solver. The interface has
 * to rely on files and is made thread-safe through the use of uniquely named
 * temporary folder (see TempDir). For this reason this is a move-only type.
 */
class Hom4ps2 {
public:
  /**
   * The homotopy types available in HOM4PS2.
   * Linear is usually faster for finding stationary points of quartic
   * polynomials.
   */
  enum class HomType { polyhedral = 1, linear = 2 };

  /**
   * Solves a system of polynomial equations using HOM4PS2. This function is the
   * required SolverPolicy interface. It takes a system of equations and names
   * for the variables (ordered as they are in the polynomial) and returns a
   * vector of solutions (where the fields are orderes as in varnames).
   * @param equations the system of equations to solve
   * @param varnames  the variable names corresponding to equations, **must not
   * contain any whitespace**
   * @return the solutions of the system ordered as varnames
   */
  std::vector<std::vector<double>>
  Call(const std::vector<Utilities::Polynomial> &equations,
       const std::vector<std::string> &varnames);

  /**
   * Can also be used to change the homotopy type from the default if needed.
   * @param  path    path where the temporary directory will be created
   * @param  homtype homotopy type
   */
  explicit Hom4ps2(const std::string &path = ".",
                   HomType homtype = HomType::linear);

private:
  enum class OnBlowup { throwEx, ignore };

  void WriteInput(const std::vector<Utilities::Polynomial> &equations,
                  const std::vector<std::string> &varnames);

  void Run();

  std::vector<std::vector<double>>
  ReadResult(const std::vector<std::string> &varnames,
             OnBlowup inBlowup = OnBlowup::throwEx);

  Utilities::TempDir folder_;
  const std::string command_;
};

class Hom4ps2Blowup : public std::runtime_error {
public:
  Hom4ps2Blowup();
};

class Hom4ps2RunError : public std::runtime_error {
public:
  Hom4ps2RunError(int exitStatus, EVADE::Utilities::TempDir &folder,
                  const std::string &callCommand);
};

class Hom4ps2ReadError : public std::runtime_error {
public:
  Hom4ps2ReadError(EVADE::Utilities::TempDir &folder, size_t nTot,
                   size_t nReal);
};

} // namespace Solver
} // namespace EVADE
