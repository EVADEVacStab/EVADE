find_program(
  BERTINI_EXECUTABLE bertini
  DOC "bertini executable"
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args( BERTINI
  FOUND_VAR
    BERTINI_FOUND
  REQUIRED_VARS
    BERTINI_EXECUTABLE
)
