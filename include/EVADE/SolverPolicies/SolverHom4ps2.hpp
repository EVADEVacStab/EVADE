#ifndef SOLVERPOLICIES_SOLVERHOM4PS2_H
#define SOLVERPOLICIES_SOLVERHOM4PS2_H
/** @file */
#include <vector>

#include "EVADE/Polynomial.hpp"

/**
 * SolverPolicy interfacing with the HOM4PS2 homotopy solver.
 */
class SolverHom4ps2 {
  struct Hom4ps2Folder
  {
    std::string path_;

    /**
     * Creates a subfolder of path with a *hopefully* unique name based on
     * PID and current time. It then copies the HOM4PS2 binary to this folder
     * for use by the Solver. This makes the class multiprocessing-safe and
     * should also make it *somewhat* thread-safe.
     * @param path prefix path for the working directory
     */
    explicit Hom4ps2Folder(const std::string& path);

    /**
     * Cleans up the HOM4PS2 working directory. Only removes the directory if no
     * unexpectes files are present.
     */
    ~Hom4ps2Folder();

    // this is a move only type
    Hom4ps2Folder(Hom4ps2Folder&&)            = default;
    Hom4ps2Folder& operator=(Hom4ps2Folder&&) = default;

    Hom4ps2Folder(const Hom4ps2Folder&)            = delete;
    Hom4ps2Folder& operator=(const Hom4ps2Folder&) = delete;
  }
  folder_;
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
   * Constructor to set the path *to the folder* containing the hom4ps2 executable.
   * Can also be used to change the homotopy type from the default if needed.
   * @param  path    path to the HOM4PS2 executable
   * @param  homtype homotopy type
   */
  explicit SolverHom4ps2(const std::string& path,
                         HomType            homtype = HomType::linear);

private:
  void WriteInput(const std::vector<Polynomial>&  equations,
                  const std::vector<std::string>& varnames);

  int Run();

  std::vector<std::vector<double> > ReadResult(const std::vector<std::string>& varnames);

  const HomType homtype_;
};

#endif
