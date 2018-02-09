#ifndef SOLVERPOLICIES_SOLVERBERTINI_H
#define SOLVERPOLICIES_SOLVERBERTINI_H
/** @file */
#include <vector>

#include "EVADE/Polynomial.hpp"

/**
 * SolverPolicy interfacing with the Bertini homotopy solver.
 * Since Bertini is a binary this interfacing has to happen via files.
 * This means that this policy is **not threadsafe** at all.
 * There must never be more than one object of this class for a given path.
 */
class SolverBertini {
public:

  /**
   * Solves a system of polynomial equations using Bertini.
   * This function is the required SolverPolicy interface.
   * It takes a system of equations and names for the variables (ordered as they are in the polynomial)
   * and returns a vector of solutions (where the fields are orderes as in varnames).
   * @param equations the system of equations to solve
   * @param varnames  the variable names corresponding to equations
   * @return the solutions of the system ordered as varnames
   */
  std::vector<std::vector<double> > Call(const std::vector<Polynomial>&  equations,
                                         const std::vector<std::string>& varnames);

  /**
   * Constructor to set the directory in which bertini should be run.
   * @param  path     path to the directory
   * @param  nThreads number of parallel threads to use, 1 for serial processing
   */
  explicit SolverBertini(std::string path = "",
                         int         nThreads = 1);

private:
  void WriteInput(const std::vector<Polynomial>&  equations,
                  const std::vector<std::string>& varnames);

  int Run();

  std::vector<std::vector<double> > ReadResult(const std::vector<std::string>& varnames);

  std::string path_;
  int nThreads_;
};

#endif
