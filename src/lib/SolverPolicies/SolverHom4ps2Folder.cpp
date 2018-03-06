#include "EVADE/SolverPolicies/SolverHom4ps2.hpp"

#include "config.h"

#include <chrono>
#include <fstream>
#include <unistd.h>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

SolverHom4ps2::Hom4ps2Folder::Hom4ps2Folder(const std::string& path) : path_{path} {
  if (path_.size() > 0) {
    if (path_.rfind("/") != path_.size() - 1) {
      path_ += "/";
    }
  }
  // create unique directory name
  path_ += "HOM4PS2_" + std::to_string(getpid());
  path_ += "_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + "/";
  // create directory structure path/unique_dir_name/bin
  std::string mkdirCmd = "mkdir -p " + path_ + "bin";
  if (std::system(mkdirCmd.c_str()) != 0) {
    throw(std::runtime_error("Could not create HOM4PS2 working directory: " + mkdirCmd));
  }
  //link the hom4ps2 main script
  std::string lnCMD = "ln -s " + std::string(HOM4PS2) + " " + path_;
  if (std::system(lnCMD.c_str()) != 0) {
    throw(std::runtime_error("Could not symlink HOM4PS2 into working directory: " + lnCMD));
  }
  //link the hom4ps2 subexecutable flwcrv
  lnCMD.erase(lnCMD.rfind("/hom4ps2"), std::string::npos);
  lnCMD += "/bin/flwcrv " + path_ + "bin";
  if (std::system(lnCMD.c_str()) != 0) {
    throw(std::runtime_error("Could not symlink HOM4PS2 into working directory: " + lnCMD));
  }
  //link the hom4ps2 subexecutable sym2num
  lnCMD.erase(lnCMD.rfind("/flwcrv"), std::string::npos);
  lnCMD += "/sym2num " + path_ + "bin";
  if (std::system(lnCMD.c_str()) != 0) {
    throw(std::runtime_error("Could not symlink HOM4PS2 into working directory: " + lnCMD));
  }
}



SolverHom4ps2::Hom4ps2Folder::~Hom4ps2Folder() {
  if (!path_.empty()) { // no longer owns any path
    // delete hom4ps2 files
    std::string rmCMD = "rm -f " + path_ + "*.sym ";
    rmCMD += path_ + "data.roots ";
    rmCMD += path_ + "hom4ps2 ";
    rmCMD += path_ + "bin/flwcrv ";
    rmCMD += path_ + "bin/input.num ";
    rmCMD += path_ + "bin/sym2num ";
    std::system(rmCMD.c_str());
    // delete directories if no other files present
    std::string rmdirCMD = "rmdir " + path_ + "/bin " + path_;
    std::system(rmdirCMD.c_str());
  }
}
