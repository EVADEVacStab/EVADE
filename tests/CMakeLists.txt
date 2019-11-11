add_library(Catch main.cpp)
target_include_directories(Catch INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(
  tests
  ${CMAKE_SOURCE_DIR}/src/bin/ParameterReader.cpp
  ${CMAKE_SOURCE_DIR}/src/bin/StabilityOutput.cpp
  test_Approx.cpp
  test_BFB.cpp
  test_BounceQuartic.cpp
  test_FieldspaceDirection.cpp
  test_FieldspacePoint.cpp
  test_MSSM.cpp
  test_polynomial.cpp
  test_reader.cpp
  test_ScalingGeneric.cpp
  test_SolverHom4ps2.cpp
  test_StationarityConditions.cpp
  test_TunnelingCalculator.cpp
  test_Utilities.cpp)
if(BERTINI_FOUND)
  target_sources(tests PRIVATE test_SolverBertini.cpp)
endif(BERTINI_FOUND)
if(SLHALib_FOUND)
  target_sources(tests PRIVATE test_SLHALib.cpp)
endif(SLHALib_FOUND)

target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/src/bin/
                                         ${CMAKE_BINARY_DIR}/include)
target_link_libraries(tests PRIVATE EVADE Catch)
if(SLHALib_FOUND)
  target_link_libraries(tests Catch ${PROJECT_NAME} SLHALib gfortran)
endif()
set(PARSE_CATCH_TESTS_ADD_TO_CONFIGURE_DEPENDS ON)
set(PARSE_CATCH_TESTS_ADD_TARGET_IN_TEST_NAME OFF)
include(ParseAndAddCatchTests)
parseandaddcatchtests(tests)

if(NOT BERTINI_FOUND)

endif(NOT BERTINI_FOUND)

add_executable(CompilationTests CompilationTests.cpp)
target_link_libraries(CompilationTests EVADE)
