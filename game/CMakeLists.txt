add_executable(game
        src/main.cpp
        src/game/Game.cpp
)

target_link_libraries(game PRIVATE engine)

# Make the game's src/ directory available to the game target so includes like "settings.h" work
target_include_directories(game PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_include_directories(engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

target_compile_features(game PRIVATE cxx_std_20)

# MacOS output
set_target_properties(game PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build_target/macos
)

# WASM flags handled by build_wasm.sh
if(EMSCRIPTEN)
    set_target_properties(game PROPERTIES
            SUFFIX ".html"
            RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build_target/wasm
    )

    target_link_options(game PRIVATE
            -sUSE_SDL=2
            -sALLOW_MEMORY_GROWTH=1
            -sFULL_ES3=1
            --shell-file ${CMAKE_SOURCE_DIR}/web/shell.html
    )
endif()