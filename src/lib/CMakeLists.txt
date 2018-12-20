add_subdirectory(BouncePolicies)
add_subdirectory(Models)
add_subdirectory(OptimizationPolicies)
add_subdirectory(ScalingPolicies)
add_subdirectory(SolverPolicies)
add_subdirectory(Utilities)
add_subdirectory(Fieldspace)

add_library(${PROJECT_NAME}
  FieldspacePoint.cpp 
  $<TARGET_OBJECTS:Fieldspace>
  $<TARGET_OBJECTS:BouncePolicies>
  $<TARGET_OBJECTS:ScalingPolicies>
  $<TARGET_OBJECTS:SolverPolicies>
  $<TARGET_OBJECTS:Utilities>
)
target_link_libraries(${PROJECT_NAME})

if(CMAKE_BUILD_TYPE STREQUAL "DEBUG")
  add_library(DummyCPPs OBJECT
    TunnellingCalculator.cpp
    OptimizationPolicies/Unoptimized.cpp
    ScalingPolicies/Unscaled.cpp
    EVADE.cpp
    StationarityConditions.cpp
  )
endif(CMAKE_BUILD_TYPE STREQUAL "DEBUG")
