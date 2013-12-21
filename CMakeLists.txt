# The Paren Programming Language

add_library(libparen libparen.cpp)
add_executable(paren paren.cpp)
target_link_libraries(paren libparen)
