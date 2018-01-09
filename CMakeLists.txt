cmake_minimum_required(VERSION 3.1)
project(EVADE)
set(VERSION_MAJOR   0   CACHE STRING "Project major version number.")
set(VERSION_MINOR   0   CACHE STRING "Project minor version number.")
set(VERSION_PATCH   1   CACHE STRING "Project patch version number.")

include(CTest)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -pedantic -Wall -Wextra -Wmissing-declarations -Wmissing-include-dirs -Wshadow -Wconversion -Wuseless-cast")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -pedantic -Wall -Wextra -Werror")

include_directories (${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(src)

add_subdirectory(tests)

find_package(Doxygen
						 REQUIRED dot)
find_program(HOM4PS2 hom4ps2 PATHS ${HOM4PS2_DEFAULT_PATH} )

if(DOXYGEN_FOUND)
		set(doxyfile_in ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in)
		set(doxyfile ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)
		configure_file(${doxyfile_in} ${doxyfile} @ONLY)

		add_custom_target(doc
			COMMAND ${DOXYGEN_EXECUTABLE} ${doxyfile}
			WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
			COMMENT "Generating Documentation with Doxygen")

endif()
