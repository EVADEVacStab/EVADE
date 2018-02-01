
file(GLOB MAIN_CONFS "${CMAKE_SOURCE_DIR}/src/EVADE_*.cpp")

foreach(MAIN_CONF ${MAIN_CONFS})
	get_filename_component(TARGET_NAME ${MAIN_CONF} NAME_WE)
	add_executable(${TARGET_NAME} ParameterReader.cpp StabilityOutput.cpp main.cpp)
	target_compile_definitions(${TARGET_NAME} PUBLIC -DMAINCONF=\"${MAIN_CONF}\")
	target_link_libraries(${TARGET_NAME} ${PROJECT_NAME})
endforeach(MAIN_CONF)
