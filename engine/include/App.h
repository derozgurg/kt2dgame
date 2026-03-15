#ifndef ENGINE_APP_H
#define ENGINE_APP_H

#include <memory>
#include <SDL.h>
#include <iostream>
#include "display/Stage.h"

class App {
public:
    App();
    ~App();

    bool init(Stage* stage, const int width, const int height, double targetFps = 60.0);
    void run();
    void stop();
    [[nodiscard]] bool isRunning() const;

    // Called from the Emscripten main-loop callback to perform one frame.
    void emsLoopIteration();

    // Emscripten timing / profiling state (kept available on all builds
    // because App.cpp references these members regardless of platform).
    double ems_last_time_ = 0.0;
    double ems_profileWindowStart_ = 0.0;
    int ems_profileFrames_ = 0;
    double ems_totalUpdateMs_ = 0.0;
    double ems_totalRenderMs_ = 0.0;

private:
    // handle platform events
    void processEvents();

    // optional profiling helpers (implemented in .cpp)
    void updatePerformanceStats(double frameTime, double activeTime);
    void drawPerformanceOverlay();

    Stage* stage_ = nullptr;
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool running_ = false;
    double targetFps_ = 60.0;

#ifdef __EMSCRIPTEN__
    // pointer to loop state allocated for emscripten main loop
    void* ems_loop_state_ = nullptr;
#endif
};

#endif
