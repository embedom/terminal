cmake_minimum_required(VERSION 3.22)

project(terminal
    VERSION 1.1.0
    LANGUAGES C
)

set(SEGGER_RTT_SOURCES
    SeggerRTT/SEGGER_RTT.c
    SeggerRTT/SEGGER_RTT_printf.c
)

add_library(terminal STATIC
    Terminal/terminal.c
    ${SEGGER_RTT_SOURCES}
)

target_include_directories(terminal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Terminal
    ${CMAKE_CURRENT_SOURCE_DIR}/SeggerRTT
    ${CMAKE_CURRENT_SOURCE_DIR}/Config
)

if(ENABLE_CLANG_TIDY)
    set_source_files_properties(${SEGGER_RTT_SOURCES} PROPERTIES SKIP_LINTING ON)
endif()
