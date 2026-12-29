cmake_minimum_required(VERSION 3.16)
project(oracle_s1 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(oracle_s1 SHARED
    src/oracle_s1.cpp
    src/seq.c
)

target_include_directories(oracle_s1 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_compile_options(oracle_s1 PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-include "${CMAKE_CURRENT_SOURCE_DIR}/src/core.h">
)

find_package(ALSA QUIET)
if(TARGET ALSA::asound)
    target_link_libraries(oracle_s1 PRIVATE ALSA::asound)
elseif(ALSA_FOUND AND ALSA_LIBRARIES)
    target_link_libraries(oracle_s1 PRIVATE ${ALSA_LIBRARIES})
endif()
