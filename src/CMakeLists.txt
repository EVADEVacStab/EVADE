add_library(Approx Approx.cpp)

add_library(FieldspacePoint FieldspacePoint.cpp)
target_link_libraries(FieldspacePoint Approx)

add_library(Utilities Utilities.cpp)

add_library(SolverHom4ps2 SolverPolicies/SolverHom4ps2.cpp)
target_link_libraries(SolverHom4ps2 Utilities)

add_library(StationarityConditions
Approx.cpp Utilities.cpp FieldspacePoint.cpp
SolverPolicies/SolverHom4ps2.cpp
ScalingPolicies/ScalingNone.cpp ScalingPolicies/ScalingGeneric.cpp
Models/ModelDummy.cpp)
