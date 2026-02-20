cmake_minimum_required(VERSION 3.10)
project(MyOS C)

include_directories(kernel arch drivers lib .)
file(GLOB_RECURSE SOURCES "kernel/*.c" "arch/*.c" "drivers/*.c" "lib/*.c")
file(GLOB_RECURSE HEADERS "kernel/*.h" "arch/*.h" "drivers/*.h" "lib/*.h")
add_executable(MyOS ${SOURCES} ${HEADERS})