set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR})

add_library(Catch main.cpp)
target_include_directories(Catch INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(Catch PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_BINARY_DIR}")



set(PARSE_CATCH_TESTS_ADD_TO_CONFIGURE_DEPENDS ON)
option(PARSE_CATCH_TESTS_ADD_TARGET_IN_TEST_NAME OFF)


file(GLOB SOURCE_FILES "test_*.cpp")
add_executable(tests ${SOURCE_FILES}
	${CMAKE_SOURCE_DIR}/src/bin/ParameterReader.cpp
  ${CMAKE_SOURCE_DIR}/src/bin/StabilityOutput.cpp
)
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/src/bin/)
if(SLHALib_FOUND)
  target_link_libraries(tests Catch ${PROJECT_NAME} EVADEModels SLHALib gfortran)
else()
  target_link_libraries(tests Catch ${PROJECT_NAME} EVADEModels)
endif()
set_target_properties(tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_BINARY_DIR}")
include(ParseAndAddCatchTests)
ParseAndAddCatchTests(tests)

add_executable(CompilationTests CompilationTests.cpp)
target_link_libraries(CompilationTests EVADE EVADEModels)
