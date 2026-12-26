cmake_minimum_required(VERSION 3.16)
project(mmxdos-android C)
add_link_options(-Wl,-z,max-page-size=16384)            # phones with 16 KB pages
add_compile_options(-ffile-prefix-map=${SDL_SOURCE}=SDL2)  # no folders of the builder's in the library
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory(${SDL_SOURCE} sdl)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../port port)
