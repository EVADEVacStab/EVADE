file(GLOB SOURCE_FILES "Solver*.cpp")
add_library(SolverPolicies ${SOURCE_FILES} )
target_link_libraries(SolverPolicies PRIVATE Utilities)
