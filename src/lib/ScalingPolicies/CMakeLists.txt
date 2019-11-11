add_library(ScalingPolicies OBJECT
  Generic.cpp
)
target_include_directories(ScalingPolicies SYSTEM PRIVATE ${EIGEN3_INCLUDE_DIR})
