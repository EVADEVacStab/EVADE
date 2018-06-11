set(Solver_SOURCES)

if(HOM4PS2_FOUND)
	list(APPEND Solver_SOURCES SolverHom4ps2.cpp)
endif(HOM4PS2_FOUND)

if(BERTINI_FOUND)
	list(APPEND Solver_SOURCES SolverBertini.cpp)
endif(BERTINI_FOUND)

add_library(SolverPolicies ${Solver_SOURCES})
target_link_libraries(SolverPolicies PRIVATE Utilities)
