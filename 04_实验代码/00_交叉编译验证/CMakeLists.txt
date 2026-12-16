cmake_minimum_required(VERSION 3.16)
project(hello_rk3588 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(hello_rk3588 main.c)
target_compile_options(hello_rk3588 PRIVATE -Wall -Wextra -O2 -g)
