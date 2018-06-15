find_program(
  HOM4PS2_EXECUTABLE hom4ps2
  HINTS "${TOOLSDIR}/HOM4PS2"
  DOC "path to hom4ps2"
)

# If it is already there the user is responsible for checking if the program works
if(HOM4PS2_EXECUTABLE)
  set(HOM4PS2_WORKING TRUE)
endif()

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
    find_program(
      HOM4PS2_EXECUTABLE hom4ps2
      HINTS "${TOOLSDIR}/HOM4PS2"
      DOC "path to hom4ps2"
    )
    message(STATUS "Testing the downloaded HOM4PS2...")
    execute_process(
      COMMAND echo 1
      COMMAND ./hom4ps2 equations/barry.sym
      RESULT_VARIABLE HOM4PS2_RESULT
      WORKING_DIRECTORY "${TOOLSDIR}/HOM4PS2"
    )
    if(HOM4PS2_RESULT EQUAL 0)
      set(HOM4PS2_WORKING TRUE)
    else()
      set(HOM4PS2_WORKING FALSE)
    endif()
	ENDIF (HOM4PS2_FIND_REQUIRED)
ENDIF(NOT HOM4PS2_EXECUTABLE)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args( HOM4PS2
  FOUND_VAR
    HOM4PS2_FOUND
  REQUIRED_VARS
    HOM4PS2_EXECUTABLE
    HOM4PS2_WORKING
)
