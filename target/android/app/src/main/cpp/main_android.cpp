#include <SDL.h>
#include "settings.h"
#include "App.h"
#include "game/Game.h"

extern "C" int SDL_main(int argc, char *argv[]) {
    (void)argc; (void)argv;

    Game game;
    App app;

    // Passing 0, 0 to let SDL use the native window size on Android
    if (!app.init(&game, 0, 0, 60.0f)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to initialize app.");
        return 1;
    }

    app.run();
    return 0;
}
