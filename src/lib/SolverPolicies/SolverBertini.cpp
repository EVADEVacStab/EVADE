#include "EVADE/SolverPolicies/SolverBertini.hpp"

#include <fstream>
#include <limits>
#include <algorithm>
#include <iostream>
#include <complex>
#include <stdexcept>


SolverBertini::SolverBertini(
  std::string path,
  int         nThreads) : path_{std::move(path)}, nThreads_{nThreads} {
  if (path_.rfind("/") != path_.size() - 1) {
    path_ += "/";
  }
  std::ofstream f(path_ + "raw_data");
  if (!f.good()) {
    throw std::runtime_error("Invalid Bertini run path:" + path_);
  }
}



std::vector<std::vector<double> > SolverBertini::Call(
    const std::vector<Polynomial>&  equations,
    const std::vector<std::string>& varnames) {
  WriteInput(equations, varnames);
  int status = Run();
  if (status != 0) {
    throw(std::runtime_error("Bertini returned non-zero exit status: " + std::to_string(status)));
  }
  return ReadResult(varnames);
}



std::vector<std::vector<double> > SolverBertini::ReadResult(const std::vector<std::string>& varnames) {
  std::ifstream ifile(path_ + "real_finite_solutions");
  if (ifile) {
    int nsol;
    ifile >> nsol;
    std::vector<std::vector<double> > result(nsol, std::vector<double>(varnames.size()));
    double dump;
    for (auto& solution : result) {
      for (auto& var : solution) {
        if (!ifile.good()) {
          throw std::runtime_error("Parse error in " + path_ + "real_finite_solutions");
        }
        ifile >> var >> dump;
      }
    }
    return result;
  } else {
    throw std::runtime_error("Bertini output file " +
                             path_ +
                             "real_finite_solutions could not be opened.");
  }
}



int SolverBertini::Run() {
  std::string command;
  if (path_.size() != 0) {
    command += "cd " + path_ + "; ";
  }
  if (nThreads_ <= 1) {
    command += "bertini >/dev/null";
  } else {
    command += "mpirun -np " + std::to_string(nThreads_) + " bertini >/dev/null";
  }
  return std::system(command.c_str());
}



void SolverBertini::WriteInput(
    const std::vector<Polynomial>&  equations,
    const std::vector<std::string>& varnames) {
  std::ofstream ofile;
  ofile.open(path_ + std::string("input"));
  ofile << "CONFIG" << std::endl;
  ofile << "MPTYPE: 0;" << std::endl;
  ofile << "FINALTOL: 1e-5" << std::endl;
  ofile << "END;" << std::endl;
  ofile << "INPUT" << std::endl;
  // write variables
  ofile << "variable_group ";
  for (size_t i = 0; i != varnames.size(); ++i) {
    if (i != 0) {
      ofile << ", ";
    }
    ofile << varnames[i];
  }
  ofile << ";" << std::endl;
  // write function names
  ofile << "function ";
  std::vector<std::string> pnames(equations.size(), "f");
  for (size_t i = 0; i != pnames.size(); ++i) {
    pnames[i] += std::to_string(i);
    if (i != 0) {
      ofile << ", ";
    }
    ofile << pnames[i];
  }
  ofile << ";" << std::endl;
  // write functions
  for (size_t i = 0; i != pnames.size(); ++i) {
    ofile << pnames[i] << " = "
          << equations[i].ToString(varnames, std::numeric_limits<double>::max_digits10)
          << ";" << std::endl;
  }
  ofile << "END;" << std::endl;
}
