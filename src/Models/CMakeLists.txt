file(GLOB SOURCE_FILES "*.cpp")
add_library(Models ${SOURCE_FILES})
target_include_directories(Models PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
