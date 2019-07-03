add_executable(EVADE_MSSM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_MSSM.cpp)
target_link_libraries(EVADE_MSSM ${PROJECT_NAME} EVADEModels ConfigXX)

add_executable(EVADE_N2HDM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_N2HDM.cpp)
target_link_libraries(EVADE_N2HDM ${PROJECT_NAME} EVADEModels ConfigXX)

add_executable(EVADE_CDN2HDM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_CDN2HDM.cpp)
target_link_libraries(EVADE_CDN2HDM ${PROJECT_NAME} EVADEModels ConfigXX)

add_executable(EVADE_MSSM_B ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_MSSM_B.cpp)
target_link_libraries(EVADE_MSSM_B ${PROJECT_NAME} EVADEModels ConfigXX)

add_executable(EVADE_NMSSM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_NMSSM.cpp)
target_link_libraries(EVADE_NMSSM ${PROJECT_NAME} EVADEModels ConfigXX)

add_executable(EVADE_TRSM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_TRSM.cpp)
target_link_libraries(EVADE_TRSM ${PROJECT_NAME} EVADEModels ConfigXX)
