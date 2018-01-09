add_library(Approx Approx.cpp)

add_library(FieldspacePoint FieldspacePoint.cpp)
target_link_libraries(FieldspacePoint Approx)

add_library(Utilities Utilities.cpp)

add_library(SolverHom4ps2 SolverPolicies/SolverHom4ps2.cpp)
target_link_libraries(SolverHom4ps2 Utilities)
