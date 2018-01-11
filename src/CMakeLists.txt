add_subdirectory(Models)
add_subdirectory(ScalingPolicies)
add_subdirectory(SolverPolicies)

add_library(Utilities Utilities.cpp)

add_library(StationarityConditions
Approx.cpp FieldspacePoint.cpp)
target_link_libraries(StationarityConditions Models ScalingPolicies SolverPolicies)
