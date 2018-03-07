cmake_minimum_required(VERSION 3.1)
project(EVADE)
set(VERSION_MAJOR   0   CACHE STRING "Project major version number.")
set(VERSION_MINOR   0   CACHE STRING "Project minor version number.")
set(VERSION_PATCH   1   CACHE STRING "Project patch version number.")
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/tools/cmake")

if(POLICY CMP0057)
	cmake_policy(SET CMP0057 NEW)
endif()

include(CTest)
include(ExternalProject)

set(CMAKE_CXX_STANDARD 11)

set(default_build_type "RELEASE")
if(EXISTS "${CMAKE_SOURCE_DIR}/.git")
	set(default_build_type "DEBUG")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE "${default_build_type}" CACHE STRING "Choose the type of build." FORCE)
endif()
set(CMAKE_CXX_FLAGS_DEBUG
	"${CMAKE_CXX_FLAGS_DEBUG} -pedantic -Wall -Wextra -Wmissing-declarations -Wmissing-include-dirs -Wshadow")
set(CMAKE_CXX_FLAGS_RELEASE
	"${CMAKE_CXX_FLAGS_RELEASE} -pedantic -Wall -Wextra -Werror")



include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_BINARY_DIR})


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/bin")

find_package(Config++ REQUIRED)
find_package(Doxygen)
find_package(Bertini)

set(HOM4PS2 "${CMAKE_SOURCE_DIR}/tools/HOM4PS2/hom4ps2" CACHE FILEPATH "Path to hom4ps2")
include(GetHOM4PS2)

set(TESTDIR "${CMAKE_SOURCE_DIR}/tests")


configure_file(config.h.in config.h)

if(DOXYGEN_FOUND)
		set(doxygen_input "${PROJECT_SOURCE_DIR}/include")
		if(CMAKE_BUILD_TYPE MATCHES DEBUG)
			set(doxygen_input "${PROJECT_SOURCE_DIR}/include ${PROJECT_SOURCE_DIR}/src")
		endif()
		configure_file(${CMAKE_SOURCE_DIR}/doc/Doxyfile.in Doxyfile @ONLY)

		add_custom_target(doc
			COMMAND ${DOXYGEN_EXECUTABLE} ${doxyfile}
			WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
			COMMENT "Generating Documentation with Doxygen")
endif()

add_subdirectory(src/lib)
add_subdirectory(src/bin)
add_subdirectory(${TESTDIR})
