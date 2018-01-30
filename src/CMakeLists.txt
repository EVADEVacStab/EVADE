add_subdirectory(Models)
add_subdirectory(BouncePolicies)
add_subdirectory(ScalingPolicies)
add_subdirectory(SolverPolicies)
add_subdirectory(Utilities)

add_library(${PROJECT_NAME} FieldspacePoint.cpp Polynomial.cpp StationarityConditions.cpp TunnelingCalculator.cpp ParameterReader.cpp StabilityOutput.cpp)
target_link_libraries(${PROJECT_NAME} Models ScalingPolicies SolverPolicies BouncePolicies Utilities)

add_executable(EVADE_MSSM EVADE_MSSM.cpp)
target_link_libraries(EVADE_MSSM ${PROJECT_NAME})
