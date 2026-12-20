cmake_minimum_required(VERSION 3.20)
project(OS_lab5 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)

add_library(impl1 SHARED lib1.c)
add_library(impl2 SHARED lib2.c)

add_executable(program1 main1.c common.c)
target_link_libraries(program1 PRIVATE impl1)

add_executable(program2 main2.c common.c)
target_link_libraries(program2 PRIVATE ${CMAKE_DL_LIBS})
add_dependencies(program2 impl1 impl2)
