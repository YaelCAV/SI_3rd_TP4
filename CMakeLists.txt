cmake_minimum_required(VERSION 4.0)
project(TPSEMAPHORE C)

set(CMAKE_C_STANDARD 11)

add_executable(TPSEMAPHORE main.c
        "semaphore_client.c"
        "semaphore_client.h")

target_link_libraries(TPSEMAPHORE ${CMAKE_SOURCE_DIR}/libseg.a)