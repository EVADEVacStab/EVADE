set(Solver_SOURCES SolverHom4ps2.cpp)

if(BERTINI)
	list(APPEND Solver_SOURCES SolverBertini.cpp)
endif(BERTINI)

add_library(SolverPolicies ${Solver_SOURCES})
add_dependencies(SolverPolicies hom4ps2)
target_link_libraries(SolverPolicies PRIVATE Utilities)
