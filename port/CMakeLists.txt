cmake_minimum_required(VERSION 3.16)
project(mmxdos C)
set(CMAKE_C_STANDARD 11)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

file(GLOB ENGINE CONFIGURE_DEPENDS engine/*.c)          # from match/, by tools/port_c.py
file(GLOB ENEMIES CONFIGURE_DEPENDS engine/enemies/*.c) # from match/enemies/, by tools/port_enemies.py

# the game's memory is one block read as bytes, words and dwords
add_library(game STATIC cpu.c exe.c machine.c vga.c sound.c music.c opl.c state.c wide.c extras.c stretch.c rich.c visual.c tracks.c midi.c pack.c decoders/decoders.c decoders/mp3.c decoders/images.c decoders/soundfont.c script.c log.c cgame.c
  ../game/effects.c ../game/map.c ../game/objects.c ../game/player.c
  ../game/sprites.c ../game/video.c ../game/view.c ${ENGINE} ${ENEMIES})
if(MSVC)
  message(FATAL_ERROR "Build with GCC or Clang (on Windows: MSYS2/MinGW-w64)")
endif()
set_source_files_properties(${ENGINE} PROPERTIES COMPILE_OPTIONS "-Wno-type-limits;-Wno-restrict;-Wno-implicit-fallthrough;-Wno-sign-compare;-Wno-unused-variable;-Wno-unused-parameter;-Wno-unused-value;-Wno-unused-but-set-variable")
set_source_files_properties(${ENEMIES} PROPERTIES COMPILE_OPTIONS "-funsigned-char;-Wno-parentheses;-Wno-unused-parameter;-Wno-unused-but-set-variable;-Wno-implicit-fallthrough;-Wno-misleading-indentation;-Wno-sign-compare")
# for mmxdos-check -t: it sets enemies to states they never get to, where the original reads past an array of
# its own; stopped at once, that is told from a difference
option(BOUNDS "stop the enemies past the end of an array (for mmxdos-check -t)" OFF)
if(BOUNDS)
  set_property(SOURCE ${ENEMIES} APPEND PROPERTY COMPILE_OPTIONS "-fsanitize=bounds;-fsanitize-undefined-trap-on-error")
endif()
set_source_files_properties(try.c PROPERTIES COMPILE_OPTIONS -Wno-missing-field-initializers)
set_source_files_properties(decoders/decoders.c decoders/mp3.c decoders/images.c decoders/soundfont.c PROPERTIES COMPILE_OPTIONS -w)
target_compile_options(game PUBLIC -Wall -Wextra -fno-strict-aliasing -fwrapv -Wno-cast-function-type)
if(NOT WIN32)
  target_link_libraries(game PUBLIC m)
endif()
target_compile_definitions(game PRIVATE PORT)
target_include_directories(game PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

set(PROGRAM main.c filter.c menu.c settings.c times.c device.c touch.c)

# what the About page says: the version and the commit
file(STRINGS VERSION NUMBER LIMIT_COUNT 1)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS VERSION)
execute_process(COMMAND git log -1 --format=%h WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  OUTPUT_VARIABLE COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
set(VERSION ${NUMBER})
if(COMMIT)                                              # not in a source archive
  set(VERSION "${NUMBER} (${COMMIT})")
endif()
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../.git/logs/HEAD)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../.git/logs/HEAD)
endif()
set_source_files_properties(main.c PROPERTIES COMPILE_DEFINITIONS "VERSION=\"${VERSION}\"")

if(ANDROID)                                             # a library of the app's: see ../android
  add_library(main SHARED ${PROGRAM} phone.c)
  target_link_libraries(main game SDL2::SDL2)
  return()
endif()

add_executable(mmxdos-check check.c try.c)
target_link_libraries(mmxdos-check game)
add_executable(mmxdos-play play.c)
target_link_libraries(mmxdos-play game)

find_package(SDL2 QUIET CONFIG)
if(SDL2_FOUND)
  add_executable(mmxdos ${PROGRAM})
  if(WIN32)
    file(TO_CMAKE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../icon/mmxdos.ico" ICON)
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/icon.rc "1 ICON \"${ICON}\"\n1 24 \"${CMAKE_CURRENT_SOURCE_DIR}/mmxdos.manifest\"\n")
    enable_language(RC)
    target_sources(mmxdos PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/icon.rc)
    set_target_properties(mmxdos PROPERTIES WIN32_EXECUTABLE ON)
    target_link_options(mmxdos PRIVATE -static-libgcc)
    target_link_libraries(mmxdos winmm)
    target_link_libraries(mmxdos SDL2::SDL2main)
  endif()
  target_link_libraries(mmxdos game SDL2::SDL2)
  if(NOT WIN32)                                         # a libSDL2 beside the program goes before the system's
    set_target_properties(mmxdos PROPERTIES BUILD_RPATH "$ORIGIN" INSTALL_RPATH "$ORIGIN")
  endif()
else()
  message(STATUS "SDL2 not found: only mmxdos-check is built")
endif()
