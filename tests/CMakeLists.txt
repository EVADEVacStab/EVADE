set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR})

add_library(Catch test_main.cpp)
target_include_directories(Catch INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

if(HOM4PS2)
	get_filename_component(HOM4PS2DIR ${HOM4PS2} DIRECTORY)
	set(HOM4PS2DIR "${HOM4PS2DIR}/")
else()
	set(HOM4PS2DIR false)
endif()

set(PARSE_CATCH_TESTS_ADD_TO_CONFIGURE_DEPENDS ON)
set(TESTDIR ${CMAKE_CURRENT_SOURCE_DIR})

configure_file(testconfig.h.in testconfig.h)
file(GLOB SOURCE_FILES "*.cpp")
add_executable(tests ${SOURCE_FILES}
		${CMAKE_SOURCE_DIR}/src/bin/ParameterReader.cpp
    ${CMAKE_SOURCE_DIR}/src/bin/StabilityOutput.cpp)
target_include_directories(tests PUBLIC ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_SOURCE_DIR}/src/bin/)
target_link_libraries(tests Catch ${PROJECT_NAME})
set_target_properties(tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
include(ParseAndAddCatchTests)
ParseAndAddCatchTests(tests)
