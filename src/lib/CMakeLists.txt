add_subdirectory(Models)
add_subdirectory(BouncePolicies)
add_subdirectory(ScalingPolicies)
add_subdirectory(SolverPolicies)
add_subdirectory(Utilities)

add_library(${PROJECT_NAME}
  FieldspacePoint.cpp StationarityConditions.cpp TunnelingCalculator.cpp
  $<TARGET_OBJECTS:BouncePolicies>
  $<TARGET_OBJECTS:ScalingPolicies>
  $<TARGET_OBJECTS:SolverPolicies>
  $<TARGET_OBJECTS:Utilities>
)
target_link_libraries(${PROJECT_NAME})
