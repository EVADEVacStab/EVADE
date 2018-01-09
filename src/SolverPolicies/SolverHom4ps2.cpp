#include "SolverHom4ps2.hpp"

#include <fstream>
#include <limits>
#include <algorithm>
#include <iostream>
#include <complex>
#include <stdexcept>

#include "src/Utilities.hpp"

SolverHom4ps2::SolverHom4ps2(
  std::string path,
  HomType     homtype) : path_{std::move(path)}, homtype_{homtype} {}



std::vector<std::vector<double> > SolverHom4ps2::Call(
    const std::vector<Polynomial>&  equations,
    const std::vector<std::string>& varnames) {
  WriteInput(equations, varnames);
  int status = Run();
  if (status != 0) {
    throw(std::runtime_error("HOM4PS2 returned non-zero exit status: " + std::to_string(status)));
  }
  return ReadResult(varnames);
}



void SolverHom4ps2::WriteInput(
    const std::vector<Polynomial>&  equations,
    const std::vector<std::string>& varnames) {
  std::ofstream ofile;
  ofile.open(path_ + std::string("test.sym"));
  ofile.precision(std::numeric_limits<double>::max_digits10);
  ofile << "{\n";
  for (const auto& eq : equations) {                                                                   // iterate over equations, each one gets a row
    ofile << std::noshowpos << std::fixed;                                                             // avoid leading + signs (HOM4PS2 will not work otherwise)
    for (const auto& monomial : eq) {                                                                  // iterate over individual terms
      if (monomial.second != 0.0) {
        ofile << monomial.second << std::showpos;                                                      // write coefficient
        for (size_t i = 0; i < varnames.size(); ++i) {
          if (monomial.first[i] != 0) {
            ofile << std::noshowpos << "*" << varnames[i] << "^" << monomial.first[i] << std::showpos; // write variables
          }
        }
      }
    }
    ofile << ";" << std::endl;                                   // finish the equation and line
  }
  ofile << "}" << std::endl;                                     // finish the file
  ofile.close();
}



int SolverHom4ps2::Run() {
  std::string command = "cd " + path_ + ";echo '" + std::to_string(static_cast<int>(homtype_)) + "\\n' | ./hom4ps2 test.sym >/dev/null";
  return std::system(command.c_str());
}



std::vector<std::vector<double> > SolverHom4ps2::ReadResult(const std::vector<std::string>& varnames) {
  auto names_to_ids = [&varnames](std::string name) -> size_t { return static_cast<size_t>(std::find(varnames.begin(), varnames.end(), name) - varnames.begin()); };

  std::vector<std::vector<double> > result;
  std::ifstream ifile;
  ifile.open(path_ + std::string("data.roots"));
  if (ifile) {
    std::string temp;

    // first go to where the order of variables is written
    while (getline(ifile, temp)) {
      if (temp.compare("  The order of variables : ") == 0) {
        break;
      }
    }
    // extract order of variables
    std::vector<size_t> order;
    while (ifile >> temp && temp.compare("===============>") != 0) {
      order.push_back(names_to_ids(temp));
    }
    // get the total number of solutions and the number of real solutions
    while (ifile >> temp && temp.compare("=") != 0) { // jump to next single =
    }
    size_t n_roots;
    ifile >> n_roots;
    while (ifile >> temp && temp.compare("=") != 0) { // jump to next single =
    }
    size_t n_r_roots;
    ifile >> n_r_roots;
    while (ifile >> temp && temp.compare("=") != 0) { // jump to next single =
    }
    size_t n_paths;
    ifile >> n_paths;
    while (ifile >> temp && temp.compare("=") != 0) { // jump to next single =
    }
    size_t n_blow;
    ifile >> n_blow;
    //check for blowup
    if (n_blow > 0) {
      std::cerr << "WARNING: Blowup in Hom4PS2!" << std::endl;
    }

    // create point buffer
    std::vector<std::complex<double> > point(varnames.size(), 0);
    // go back to beginning
    ifile.seekg(0, ifile.beg);

    size_t n_read = 0;
    while (ifile >> point[order[0]]) {
      // read remainder of point into buffer
      for (size_t i = 1; i != order.size(); ++i) {
        ifile >> point[order[i]];
      }
      // if point is real write it to a vev configuration...
      if (IsRealVector(point)) {
        result.push_back(RealPart(point));
      }
      // skip over the remaining lines for this point
      while (ifile >> temp) {
        if (temp.compare("---------------------------------------") == 0) {
          break;
        }
      }
      n_read++;
    }
    ifile.close();
    if (n_read != n_roots) {
      std::cerr << "Not all HOM4PS2 roots read!" << std::endl;
    }
    if (result.size() > n_r_roots) {
      std::cerr << "More real roots were read than expected." << std::endl;
    } else if (result.size() < n_r_roots) {
      std::cerr << "Not all real HOM4PS2 roots read!" << std::endl;
    }
  } else {
    std::cerr << "HOM4PS2 result file could not be opened!" << std::endl;
  }
  return result;
}
