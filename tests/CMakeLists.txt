add_library(Catch test_main.cpp)
target_include_directories(Catch INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(ApproxTest test_Approx.cpp)
target_link_libraries(ApproxTest Catch Approx)
add_test(ApproxTest ApproxTest)
