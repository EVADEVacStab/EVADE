add_library(Approx Approx.cpp)

add_library(FieldspacePoint FieldspacePoint.cpp)
target_link_libraries(FieldspacePoint Approx)
