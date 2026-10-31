cmake_minimum_required(VERSION 4.3)
project(shopflow C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(shopflow
        main.c
        types.h
        utils.h
        command.h
        utils.c)
