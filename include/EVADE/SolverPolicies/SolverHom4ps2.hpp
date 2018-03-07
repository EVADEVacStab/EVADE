#ifndef SOLVERPOLICIES_SOLVERHOM4PS2_H
#define SOLVERPOLICIES_SOLVERHOM4PS2_H
/** @file */
#include "EVADE/Polynomial.hpp"
#include "EVADE/Utilities/TempDir.hpp"

#include <vector>


/**
 * SolverPolicy interfacing with the HOM4PS2 homotopy solver. The interface has
 * to rely on files and is made thread-safe through the use of uniquely named
 * temporary folder (see TempDir). For this reason this is a move-only type.
 */
class SolverHom4ps2 {
  TempDir folder_;
public:

  /**
   * The homotopy types available in HOM4PS2.
   * Linear is usually faster for finding stationary points of quartic polynomials.
   */
  enum class HomType
  {
    polyhedral = 1, linear = 2
  };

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
  std::vector<std::vector<double> > Call(const std::vector<Polynomial>&  equations,
                                         const std::vector<std::string>& varnames);

  /**
   * Can also be used to change the homotopy type from the default if needed.
   * @param  path    path where the temporary directory will be created
   * @param  homtype homotopy type
   */
  explicit SolverHom4ps2(const std::string& path = ".",
                         HomType            homtype = HomType::linear);

private:
  void WriteInput(const std::vector<Polynomial>&  equations,
                  const std::vector<std::string>& varnames);

  int Run();

  std::vector<std::vector<double> > ReadResult(const std::vector<std::string>& varnames);

  const HomType homtype_;
};

#endif
