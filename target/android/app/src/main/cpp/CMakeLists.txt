cmake_minimum_required(VERSION 3.10)
project(cgrapchstd2_android_native)

# Use modern C++ standard required by the project
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable 16 KB page size support for NDK r27+
set(ANDROID_SUPPORT_FLEXIBLE_PAGE_SIZES ON)

# Path to repo root from this file (app/src/main/cpp)
set(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
while(TRUE)
    if(EXISTS "${REPO_ROOT}/engine/include" AND EXISTS "${REPO_ROOT}/engine/src")
        break()
    endif()
    get_filename_component(REPO_ROOT "${REPO_ROOT}/.." ABSOLUTE)
    if(REPO_ROOT STREQUAL "/" OR REPO_ROOT STREQUAL "")
        message(FATAL_ERROR "Unable to find repository root (engine/include & engine/src) from ${CMAKE_CURRENT_SOURCE_DIR}")
    endif()
endwhile()
message(STATUS "cgrapchstd2 Android CMake: repo root = ${REPO_ROOT}")

# Try common locations for SDL source in the repo
set(SDL_SRC_CANDIDATES
    "${REPO_ROOT}/external/SDL"
    "${REPO_ROOT}/cmake-build-debug/_deps/sdl2-src"
    "${REPO_ROOT}/_deps/sdl2-src"
)
set(SDL_SRC_DIR "")
foreach(candidate IN LISTS SDL_SRC_CANDIDATES)
    if(EXISTS "${candidate}/CMakeLists.txt")
        set(SDL_SRC_DIR "${candidate}")
        break()
    endif()
endforeach()

# Helper function to try adding SDL from a source dir safely
function(try_add_sdl_from dir)
    if(EXISTS "${dir}/CMakeLists.txt")
        message(STATUS "Using SDL from ${dir}")
        add_subdirectory("${dir}" "${CMAKE_BINARY_DIR}/sdl2-android-build")
        return()
    endif()
endfunction()

if(NOT SDL_SRC_DIR STREQUAL "")
    try_add_sdl_from(${SDL_SRC_DIR})
else()
    message(STATUS "SDL source not found locally in candidate locations.")
    include(FetchContent OPTIONAL)
    if(COMMAND FetchContent_MakeAvailable)
        FetchContent_Declare(
            SDL2
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-2.28.5
        )
        FetchContent_MakeAvailable(SDL2)
    endif()
endif()

# Add the engine sources
add_library(engine SHARED
    ${REPO_ROOT}/engine/src/App.cpp
    ${REPO_ROOT}/engine/src/display/Stage.cpp
    ${REPO_ROOT}/engine/src/display/Container.cpp
    ${REPO_ROOT}/engine/src/display/DisplayObject.cpp
    ${REPO_ROOT}/engine/src/display/Line.cpp
)

target_include_directories(engine PUBLIC
    ${REPO_ROOT}/engine/include
)

# Link engine against SDL
if(TARGET SDL2::SDL2)
    target_link_libraries(engine PUBLIC SDL2::SDL2)
elseif(TARGET SDL2)
    target_link_libraries(engine PUBLIC SDL2)
endif()

# Build the 'main' shared library
add_library(main SHARED
    main_android.cpp
    ${REPO_ROOT}/game/src/game/Game.cpp
)

target_include_directories(main PRIVATE
    ${REPO_ROOT}/engine/include
    ${REPO_ROOT}/game/src
)

# Link main with engine and Android log library
if(CMAKE_SYSTEM_NAME STREQUAL "Android")
    find_library(LOG_LIB log)
    target_link_libraries(main PRIVATE engine ${LOG_LIB})
else()
    target_link_libraries(main PRIVATE engine)
endif()

# --- 16 KB Page Size Alignment ---
# Ensure all shared libraries are 16 KB aligned.
# This works for NDK versions older than r27 as well.
set(ALIGNMENT_FLAGS "-Wl,-z,max-page-size=16384")

foreach(target engine main SDL2 SDL2-static)
    if(TARGET ${target})
        target_link_options(${target} PRIVATE ${ALIGNMENT_FLAGS})
    endif()
endforeach()
