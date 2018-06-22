set(Solver_SOURCES "")

if(HOM4PS2_FOUND)
	list(APPEND Solver_SOURCES Hom4ps2.cpp)
endif(HOM4PS2_FOUND)

if(BERTINI_FOUND)
	list(APPEND Solver_SOURCES Bertini.cpp)
endif(BERTINI_FOUND)

add_library(SolverPolicies OBJECT ${Solver_SOURCES})
