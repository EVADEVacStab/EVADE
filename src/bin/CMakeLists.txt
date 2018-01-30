
add_executable(EVADE_MSSM ParameterReader.cpp StabilityOutput.cpp EVADE_MSSM.cpp)
target_link_libraries(EVADE_MSSM ${PROJECT_NAME})
