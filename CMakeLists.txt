cmake_minimum_required(VERSION 3.11)
project(
  EVADE
  VERSION 0.2.0
  LANGUAGES CXX)

# -------------------------------- setup cmake --------------------------------
if(POLICY CMP0074)
  cmake_policy(SET CMP0074 NEW) # use <packagename>_ROOT as search path
endif(POLICY CMP0074)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(DefaultBuildType)
# ------------------------------- dependencies --------------------------------
include(FetchContent)
# --- Get HOM4PS2
if(NOT HOM4PS2_EXECUTABLE)
  FetchContent_Declare(
    HOM4PS2
    URL http://www.math.nsysu.edu.tw/~leetsung/works/HOM4PS_soft_files/HOM4PS2_64-bit.tar.gz
    URL_MD5 134a2539faf2c0596eaf039e7ccc1677)
  FetchContent_GetProperties(HOM4PS2)
  if(NOT hom4ps2_POPULATED)
    message(STATUS "Getting HOM4PS2...")
    FetchContent_Populate(HOM4PS2)
    find_program(
      HOM4PS2_EXECUTABLE hom4ps2
      HINTS ${hom4ps2_SOURCE_DIR}
      DOC "path to hom4ps2")
    message(STATUS "Testing HOM4PS2...")
    execute_process(
      COMMAND echo 1
      COMMAND ${HOM4PS2_EXECUTABLE} equations/barry.sym
      RESULT_VARIABLE HOM4PS2_RESULT
      WORKING_DIRECTORY "${hom4ps2_SOURCE_DIR}")
    if(NOT HOM4PS2_RESULT EQUAL 0)
      message(SEND_ERROR "HOM4PS2 not working")
    endif()
  endif()
endif()

if(NOT BERTINI_EXECUTABLE)
  FetchContent_Declare(
    BERTINI
    URL https://bertini.nd.edu/BertiniLinux64_v1.6.tar.gz
    URL_MD5 4f3813e0a89a90b366fa70c799be2542)
  FetchContent_GetProperties(BERTINI)
  if(NOT bertini_POPULATED)
    message(STATUS "Getting Bertini...")
    FetchContent_Populate(BERTINI)
    find_program(
      BERTINI_EXECUTABLE bertini
      HINTS ${bertini_SOURCE_DIR}
      DOC "path to bertini")
    message(STATUS "Testing Bertini...")
    execute_process(
      COMMAND ${BERTINI_EXECUTABLE} examples/zero_dim/basic_example/input
      RESULT_VARIABLE BERTINI_RESULT
      WORKING_DIRECTORY "${bertini_SOURCE_DIR}")
    if(NOT BERTINI_RESULT EQUAL 0)
      message(SEND_ERROR "Bertini not working")
    endif()
  endif()
endif()

find_package(ConfigXX REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(Doxygen)
find_package(SLHALib)

# --------------------------- configuration variables -------------------------
set(TESTDIR "${CMAKE_SOURCE_DIR}/tests")
configure_file(config.h.in include/EVADE/config.h)

# ------------------------------- documentation -------------------------------
find_package(Doxygen)
if(DOXYGEN_FOUND)
  set(doxygen_input "${PROJECT_SOURCE_DIR}/include")
  if(CMAKE_BUILD_TYPE MATCHES DEBUG)
    list(APPEND doxygen_input "${PROJECT_SOURCE_DIR}/src")
  endif()
  set(DOXYGEN_USE_MATHJAX YES)
  set(DOXYGEN_STRIP_FROM_INC_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include")
  set(DOXYGEN_USE_MDFILE_AS_MAINPAGE "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
  doxygen_add_docs(doc "${doxygen_input}"
                   "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
endif()

# ------------------------------ subdirectories -------------------------------
add_subdirectory(src/lib)
add_subdirectory(src/bin)

# ----------------------- alias for use as subdirectory -----------------------
add_library(EVADE::EVADE ALIAS EVADE)

# -------------------------- export as cmake package --------------------------
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
  EVADEConfigVersion.cmake
  VERSION ${PACKAGE_VERSION}
  COMPATIBILITY SameMajorVersion)

export(
  TARGETS EVADE
  NAMESPACE EVADE::
  FILE EVADEConfig.cmake)
export(PACKAGE EVADE)

# ----------------------------------- ctest -----------------------------------
include(CTest)
add_subdirectory(${TESTDIR})

