cmake_minimum_required(VERSION 3.15)

project(Win32App C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

file(GLOB PAGE_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/Pages/*.c"
)

add_executable(app WIN32
    main.c
    Internal.c
    ${PAGE_SRC}
)

target_include_directories(app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Pages
)

if (MSVC)
    target_compile_options(app PRIVATE /utf-8)
else()
    target_compile_options(app PRIVATE -Wall -Wextra)
    target_link_options(app PRIVATE -mwindows -municode)
endif()