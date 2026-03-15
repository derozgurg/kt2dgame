cmake_minimum_required(VERSION 3.20)
project(cgrapchstd2 LANGUAGES C CXX)

# Export compile commands for IDEs (VSCode, clangd, etc.) so they can read the
# exact compiler flags and include paths. This helps fix false-positive IDE
# errors when the build itself succeeds.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Make game/src available globally so includes like "settings.h" resolve from
# any game source subdirectory without needing relative '../' paths.
include_directories(${CMAKE_SOURCE_DIR}/game/src)

set(BUILD_TARGET_DIR ${CMAKE_SOURCE_DIR}/target)
file(MAKE_DIRECTORY ${BUILD_TARGET_DIR})

# ===============================
# SDL2 FetchContent / bundled SDL
# ===============================
option(USE_FETCH_SDL2 "Fetch SDL2 with FetchContent" ON)
set(SDL2_GIT_TAG "release-2.28.5" CACHE STRING "")

# If the project includes a bundled copy of SDL under `external/SDL`, prefer
# that to avoid FetchContent trying to update an existing _deps/sdl2-src clone
# which can fail when no .git directory is present (common when SDL is vendored).
# Only treat the directory as bundled if it looks like an SDL source tree (has
# CMakeLists.txt or include/SDL.h). Otherwise fall back to FetchContent.
set(BUNDLED_SDL_DIR "${CMAKE_SOURCE_DIR}/external/SDL")
set(BUNDLED_SDL_VALID FALSE)
if(EXISTS "${BUNDLED_SDL_DIR}/CMakeLists.txt" OR EXISTS "${BUNDLED_SDL_DIR}/include/SDL.h")
    set(BUNDLED_SDL_VALID TRUE)
endif()

if(BUNDLED_SDL_VALID)
    message(STATUS "Using bundled SDL from ${BUNDLED_SDL_DIR}")
    # Build the bundled SDL into a separate binary dir to keep things clean.
    add_subdirectory(${BUNDLED_SDL_DIR} ${CMAKE_BINARY_DIR}/external/SDL-build EXCLUDE_FROM_ALL)
else()
    if(USE_FETCH_SDL2)
        include(FetchContent)
        set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
        cmake_policy(SET CMP0077 NEW)

        FetchContent_Declare(
                SDL2
                GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
                GIT_TAG ${SDL2_GIT_TAG}
        )
        FetchContent_MakeAvailable(SDL2)
    endif()
endif()

# ===============================
# Engine library
# ===============================
add_library(engine
        engine/src/App.cpp
        engine/src/display/Stage.cpp
        engine/src/display/Container.cpp
        engine/src/display/DisplayObject.cpp
        engine/src/display/Line.cpp
        engine/include/event/Event.h
        engine/include/event/EventDispatcher.h
        engine/include/math/Vec2.h
        engine/include/math/Mat3.h
        engine/include/math/Transform.h
        engine/include/event/EventType.h
)

target_include_directories(engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

if(TARGET SDL2::SDL2)
    # Link SDL2 as PUBLIC so targets that link `engine` (like `game`) also
    # inherit SDL2's include directories and link libraries transitively.
    target_link_libraries(engine PUBLIC SDL2::SDL2)
    # Some IDE indexers (clangd/VSCode/CLion) don't always pick up usage
    # requirements from generated FetchContent targets. Help them by adding the
    # generated SDL2 include path as a BUILD_INTERFACE to `engine` so the
    # include is visible during indexing, without affecting install or export.
    target_include_directories(engine PUBLIC
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/_deps/sdl2-src/include>
    )
endif()

target_compile_features(engine PUBLIC cxx_std_20)

# ===============================
# Game executable
# ===============================
add_executable(game
        game/src/main.cpp
        game/src/game/Game.cpp
)

target_link_libraries(game PRIVATE engine)
target_compile_features(game PRIVATE cxx_std_20)

# ===============================
# macOS build settings
# ===============================
if(APPLE)
    set_target_properties(game PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY ${BUILD_TARGET_DIR}/macos
    )

    find_library(OpenGL_LIB OpenGL)
    if(OpenGL_LIB)
        target_link_libraries(game PRIVATE ${OpenGL_LIB})
    endif()
endif()

# ===============================
# WebAssembly build settings
# ===============================
if(EMSCRIPTEN)
    set_target_properties(game PROPERTIES
            SUFFIX ".html"
            RUNTIME_OUTPUT_DIRECTORY ${BUILD_TARGET_DIR}/wasm
    )

    target_link_options(game PRIVATE
            -sUSE_SDL=2
            -sALLOW_MEMORY_GROWTH=1
            -sFULL_ES3=1
            --shell-file ${CMAKE_SOURCE_DIR}/web/shell.html
    )
endif()

# ===============================
# Android build target
# ===============================
# Prefer an 'android' directory at project root; if absent, fall back to
# 'target/android' (some workflows keep the android project under target/).
# If neither exists, create a helpful target that prints guidance but does not
# fail the overall build (avoids noisy failures in IDEs when Android support
# isn't present).
set(ANDROID_PROJECT_DIR "")
if(EXISTS "${CMAKE_SOURCE_DIR}/android")
    set(ANDROID_PROJECT_DIR "${CMAKE_SOURCE_DIR}/android")
elseif(EXISTS "${CMAKE_SOURCE_DIR}/target/android")
    set(ANDROID_PROJECT_DIR "${CMAKE_SOURCE_DIR}/target/android")
endif()

# Validate that the chosen directory looks like an Android Gradle project by
# checking for common build files.
set(ANDROID_PROJECT_VALID FALSE)
if(ANDROID_PROJECT_DIR)
    if(EXISTS "${ANDROID_PROJECT_DIR}/build.gradle" OR EXISTS "${ANDROID_PROJECT_DIR}/settings.gradle")
        set(ANDROID_PROJECT_VALID TRUE)
    endif()
endif()

# Prefer the wrapper script if present; otherwise try to find system gradle.
set(ANDROID_GRADLE_CMD "")
if(ANDROID_PROJECT_VALID)
    if(EXISTS "${ANDROID_PROJECT_DIR}/gradlew")
        set(ANDROID_GRADLE_CMD "./gradlew")
    else()
        find_program(SYSTEM_GRADLE gradle)
        if(SYSTEM_GRADLE)
            set(ANDROID_GRADLE_CMD "${SYSTEM_GRADLE}")
        endif()
    endif()
endif()

if(ANDROID_PROJECT_VALID AND ANDROID_GRADLE_CMD)
    add_custom_target(android_build
            COMMENT "Build Android package using ${ANDROID_PROJECT_DIR}"
            COMMAND ${CMAKE_COMMAND} -E echo "Invoking ${ANDROID_GRADLE_CMD} assembleDebug in ${ANDROID_PROJECT_DIR}"
            COMMAND ${CMAKE_COMMAND} -E chdir "${ANDROID_PROJECT_DIR}" ${ANDROID_GRADLE_CMD} assembleDebug
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
else()
    add_custom_target(android_build
            COMMENT "android_build target (android project or gradle not found)"
            COMMAND ${CMAKE_COMMAND} -E echo "Notice: no Android project with build.gradle/settings.gradle found in: ${CMAKE_SOURCE_DIR}/android or ${CMAKE_SOURCE_DIR}/target/android"
            COMMAND ${CMAKE_COMMAND} -E echo "Also, no Gradle runnable found: either include the Gradle wrapper 'gradlew' in the project directory or install 'gradle' in PATH."
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
endif()

# ===============================
# WASM build target (shortcut)
# ===============================
# Previously this tried to run a CMake build in ${BUILD_TARGET_DIR}/web which
# isn't a configured CMake build directory and caused errors like:
#   Error: not a CMake build directory (missing CMakeCache.txt)
# Change it to invoke the build script in target/web so IDEs can invoke the
# wasm build deterministically.
add_custom_target(wasm_build
    COMMENT "Build WebAssembly package using target/web/build_wasm.sh"
    COMMAND ${CMAKE_COMMAND} -E echo "Invoking target/web/build_wasm.sh"
    COMMAND bash "${CMAKE_SOURCE_DIR}/target/web/build_wasm.sh"
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    DEPENDS game
)