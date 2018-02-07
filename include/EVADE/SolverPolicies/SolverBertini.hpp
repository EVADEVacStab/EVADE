#ifndef SOLVERPOLICIES_SOLVERBERTINI_H
#define SOLVERPOLICIES_SOLVERBERTINI_H
/** @file */
#include <vector>

#include "EVADE/Polynomial.hpp"

/**
 * SolverPolicy interfacing with the HOM4PS2 homotopy solver.
 * Since HOM4PS2 is a binary this interfacing has to happen via files.
 * This means that this policy is **not threadsafe** at all.
 * There must never be more than one object of this class for a given path.
 */
class SolverBertini {
public:

  /**
   * Solves a system of polynomial equations using HOM4PS2.
   * This function is the required SolverPolicy interface.
   * It takes a system of equations and names for the variables (ordered as they are in the polynomial)
   * and returns a vector of solutions (where the fields are orderes as in varnames).
   * @param equations the system of equations to solve
   * @param varnames  the variable names corresponding to equations, **must not contain any whitespace**
   * @return the solutions of the system ordered as varnames
   */
  std::vector<std::vector<double> > Call(const std::vector<Polynomial>&  equations,
                                         const std::vector<std::string>& varnames);

  /**
   * Constructor to set the in which bertini should be run.
   * Can also be used to change the homotopy type from the default if needed.
   * @param  path    path to the HOM4PS2 executable
   * @param  homtype homotopy type
   */
  explicit SolverBertini(std::string path = "");

private:
  void WriteInput(const std::vector<Polynomial>&  equations,
                  const std::vector<std::string>& varnames);

  int Run();

  std::vector<std::vector<double> > ReadResult(const std::vector<std::string>& varnames);

  std::string path_;
};

#endif
