cmake_minimum_required(VERSION 3.22.1)

project("laboratorioeducativo")

add_library(
    laboratorio
    SHARED
    native-lib.cpp
    bottle_renderer.cpp
)

find_library(
    log-lib
    log
)

find_library(
    GLES-lib
    GLESv2
)

target_link_libraries(
    laboratorio
    ${log-lib}
    ${GLES-lib}
)
