file(GLOB SOURCE_FILES "*.cpp")
add_library(SolverPolicies ${SOURCE_FILES})
target_link_libraries(SolverPolicies Utilities)
