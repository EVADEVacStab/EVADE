file(GLOB SOURCE_FILES "*.cpp")
add_library(SolverPolicies ${SOURCE_FILES})
target_link_libraries(SolverPolicies Utilities)
target_include_directories(SolverPolicies PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
