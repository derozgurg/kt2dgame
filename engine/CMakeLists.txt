add_library(engine
        src/App.cpp
        src/display/Stage.cpp
        src/display/Container.cpp
        src/display/Line.cpp
)

target_include_directories(engine PUBLIC include)

if(TARGET SDL2::SDL2)
    target_link_libraries(engine PUBLIC SDL2::SDL2)
else()
    find_package(SDL2 CONFIG QUIET)
    if(TARGET SDL2::SDL2)
        target_link_libraries(engine PUBLIC SDL2::SDL2)
    else()
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(SDL2_PKG REQUIRED sdl2)
        target_include_directories(engine PUBLIC ${SDL2_PKG_INCLUDE_DIRS})
        target_link_libraries(engine PUBLIC ${SDL2_PKG_LIBRARIES})
        target_compile_options(engine PUBLIC ${SDL2_PKG_CFLAGS_OTHER})
    endif()
endif()