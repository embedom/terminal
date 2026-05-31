cmake_minimum_required(VERSION 3.22)

project(terminal
    VERSION 1.1.0
    LANGUAGES C
)

add_library(terminal STATIC
    Terminal/terminal.c
    SeggerRTT/SEGGER_RTT.c
    SeggerRTT/SEGGER_RTT_printf.c
)

target_include_directories(terminal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Terminal
    ${CMAKE_CURRENT_SOURCE_DIR}/SeggerRTT
    ${CMAKE_CURRENT_SOURCE_DIR}/Config
)
