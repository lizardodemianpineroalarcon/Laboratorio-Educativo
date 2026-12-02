cmake_minimum_required(VERSION 3.22.1)

project("laboratorioeducativo")

add_library(
    laboratorio
    SHARED
    native-lib.cpp
)

find_library(
    log-lib
    log
)

target_link_libraries(
    laboratorio
    ${log-lib}
)
