file(GLOB SOURCE_FILES "*.cpp")
add_library(ScalingPolicies ${SOURCE_FILES})
target_include_directories(ScalingPolicies PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
