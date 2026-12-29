cmake_minimum_required(VERSION 3.16)
project(ORACLE_S1 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Kept JIANT sequencer, generative, MIDI, and sample-slot sources only
set(JIANT_KEPT_SOURCES
    src/seq.c
    src/seq_live.c
    src/song_main.c
    src/song_play.c
    src/song_chain.c
    src/song_dice.c
    src/motion.c
    src/perform.c
    src/fugue.c
    src/gen.c
    src/gen_tables.c
    src/params.c
    src/project.c
    src/favorites.c
    src/settings_persist.c
    src/storage.c
    src/upreset.c
    src/midi_clock.c
    src/midi_control.c
    src/midi_learn.c
    src/drum_smp.c
    src/smp_slots.c
)

add_library(oracle_s1 SHARED
    src/oracle_s1.cpp
    ${JIANT_KEPT_SOURCES}
)

target_include_directories(oracle_s1 PRIVATE
    src
)
target_compile_options(oracle_s1 PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-include${CMAKE_CURRENT_SOURCE_DIR}/src/core.h>
)

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(ALSA alsa)
    if(ALSA_FOUND)
        target_include_directories(oracle_s1 PRIVATE ${ALSA_INCLUDE_DIRS})
        target_link_libraries(oracle_s1 PRIVATE ${ALSA_LIBRARIES})
    endif()
endif()
