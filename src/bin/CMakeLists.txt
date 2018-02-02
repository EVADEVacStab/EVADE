	add_executable(EVADE_MSSM ParameterReader.cpp StabilityOutput.cpp ConfigReader.cpp EVADE_MSSM.cpp)
	target_link_libraries(EVADE_MSSM ${PROJECT_NAME} ${CONFIG++_LIBRARY})
	target_include_directories(EVADE_MSSM PUBLIC ${CONFIG++_INCLUDE_DIR} )
