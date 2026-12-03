cmake_minimum_required(VERSION 3.15)
project(os_lab1 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(Threads REQUIRED)

add_library(usbcore STATIC
    src/app.c
    src/utils.c
    src/serial.c
    src/store.c
)
target_include_directories(usbcore PUBLIC src)

add_executable(main main.c)
target_link_libraries(main PRIVATE usbcore Threads::Threads)

add_executable(test_store src/test_store.c)
target_link_libraries(test_store PRIVATE usbcore Threads::Threads)

enable_testing()
add_test(NAME test_store COMMAND test_store)
