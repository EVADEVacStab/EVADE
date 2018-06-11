find_program(HOM4PS2_EXECUTABLE hom4ps2 HINTS "${TOOLSDIR}/HOM4PS2" DOC "path to hom4ps2")


IF(NOT HOM4PS2_EXECUTABLE)
  IF (HOM4PS2_FIND_REQUIRED)
		MESSAGE(STATUS "HOM4PS2 not found, downloading...")
		file(MAKE_DIRECTORY ${TOOLSDIR})
		file(
			DOWNLOAD
				http://www.math.nsysu.edu.tw/~leetsung/works/HOM4PS_soft_files/HOM4PS2_64-bit.tar.gz
				${CMAKE_BINARY_DIR}/HOM4PS2.tar.gz
			EXPECTED_MD5
				134a2539faf2c0596eaf039e7ccc1677
		)
		execute_process(
			COMMAND
				${CMAKE_COMMAND} -E tar xzf ${CMAKE_BINARY_DIR}/HOM4PS2.tar.gz
			WORKING_DIRECTORY
				${TOOLSDIR}
		)
		find_program(HOM4PS2 hom4ps2 HINTS "${TOOLSDIR}/HOM4PS2" DOC "path to hom4ps2")
	ENDIF (HOM4PS2_FIND_REQUIRED)
ENDIF(NOT HOM4PS2_EXECUTABLE)

execute_process(
  COMMAND ./hom4ps2 equations/barry.sym
  COMMAND echo 1
  RESULT_VARIABLE HOM4PS2_WORKING
)

find_package_handle_standard_args( HOM4PS2
  FOUND_VAR
    HOM4PS2_FOUND
  REQUIRED_VARS
    HOM4PS2_EXECUTABLE
    HOM4PS2_WORKING
)
