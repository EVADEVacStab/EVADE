file(GLOB SOURCE_FILES "*.cpp")
add_library(Utilities ${SOURCE_FILES})
target_include_directories(Utilities PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
