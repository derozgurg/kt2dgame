#include <iostream>
#include "settings.h"
#include "App.h"
#include "game/Game.h"

int main() {
    Game game;
    App app;

    if (!app.init(&game,
                  game::config::WINDOW_WIDTH,
                  game::config::WINDOW_HEIGHT,
                  game::config::TARGET_FPS)) {
        std::cerr << "Failed to initialize app." << std::endl;
        return 1;
    }

    app.run();
    return 0;
}
