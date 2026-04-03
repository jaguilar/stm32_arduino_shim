cmake_minimum_required(VERSION 3.22)

project(stm32_arduino_shim)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(
    Arduino 
    src/Arduino.cc)

target_include_directories(
    Arduino
    PUBLIC
    src/
)

target_link_libraries(
    Arduino
    PUBLIC
    stm32cubemx
    FreeRTOS
)
