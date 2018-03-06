set(Solver_SOURCES)

if(HOM4PS2)
	list(APPEND Solver_SOURCES SolverHom4ps2.cpp SolverHom4ps2Folder.cpp)
endif(HOM4PS2)

if(BERTINI)
	list(APPEND Solver_SOURCES SolverBertini.cpp)
endif(BERTINI)

add_library(SolverPolicies ${Solver_SOURCES} )
target_link_libraries(SolverPolicies PRIVATE Utilities)
