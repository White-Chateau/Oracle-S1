cmake_minimum_required(VERSION 3.16)
project(oracle_s1 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

add_compile_options(-include "${CMAKE_CURRENT_SOURCE_DIR}/src/core.h")

set(ORACLE_SOURCES
    src/oracle_s1.cpp
    src/seq.c
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/motion.c")
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/src/seq.c" SEQ_CONTENT)
    string(FIND "${SEQ_CONTENT}" "motion.c" MOTION_INCLUDED)
    if(MOTION_INCLUDED EQUAL -1)
        list(APPEND ORACLE_SOURCES src/motion.c)
    endif()
endif()

add_library(oracle_s1 SHARED ${ORACLE_SOURCES})

target_include_directories(oracle_s1 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

find_package(ALSA QUIET)
if(TARGET ALSA::asound)
    target_link_libraries(oracle_s1 PRIVATE ALSA::asound)
elseif(ALSA_FOUND AND ALSA_LIBRARIES)
    target_link_libraries(oracle_s1 PRIVATE ${ALSA_LIBRARIES})
endif()
