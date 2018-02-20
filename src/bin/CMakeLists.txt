add_executable(EVADE_MSSM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_MSSM.cpp)
target_link_libraries(EVADE_MSSM ${PROJECT_NAME} ${CONFIG++_LIBRARY})
target_include_directories(EVADE_MSSM PUBLIC ${CONFIG++_INCLUDE_DIR} )

add_executable(EVADE_N2HDM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_N2HDM.cpp)
target_link_libraries(EVADE_N2HDM ${PROJECT_NAME} ${CONFIG++_LIBRARY})
target_include_directories(EVADE_N2HDM PUBLIC ${CONFIG++_INCLUDE_DIR} )

add_executable(EVADE_MSSM_B ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_MSSM_B.cpp)
target_link_libraries(EVADE_MSSM_B ${PROJECT_NAME} ${CONFIG++_LIBRARY})
target_include_directories(EVADE_MSSM_B PUBLIC ${CONFIG++_INCLUDE_DIR} )

add_executable(EVADE_NMSSM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_NMSSM.cpp)
target_link_libraries(EVADE_NMSSM ${PROJECT_NAME} ${CONFIG++_LIBRARY})
target_include_directories(EVADE_NMSSM PUBLIC ${CONFIG++_INCLUDE_DIR} )
