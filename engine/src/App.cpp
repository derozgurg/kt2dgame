#include "App.h"
#include <SDL.h>
#include <sstream>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

// File-scope helper for Emscripten main loop
#ifdef __EMSCRIPTEN__
struct EmscriptenLoopState { App* app; };

static void delete_state(void* p) { delete static_cast<EmscriptenLoopState*>(p); }
static void emscripten_main_loop(void* arg) {
    auto* s = static_cast<EmscriptenLoopState*>(arg);
    if (!s || !s->app) return;
    s->app->emsLoopIteration();
}
#endif

App::App() = default;

App::~App() {
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    SDL_Quit();
}

bool App::init(Stage* stage, const int width, const int height, double targetFps) {
    stage_ = stage;
    targetFps_ = targetFps;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }

    window_ = SDL_CreateWindow("SDL2 Engine",
                               SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED,
                               width,
                               height,
                               SDL_WINDOW_SHOWN);

    if (!window_) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1,
                                   SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    SDL_RendererInfo info;
    SDL_GetRendererInfo(renderer_, &info);
    printf("Renderer: %s\n", info.name);

    // Allow disabling VSync for benchmarking by setting environment var CGR_NO_VSYNC=1
    if (renderer_) {
        const char* no_vsync = std::getenv("CGR_NO_VSYNC");
        if (no_vsync && std::string(no_vsync) != "0") {
            // recreate renderer without VSYNC
            SDL_DestroyRenderer(renderer_);
            renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
        }
    }

    if (!renderer_) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window_);
        return false;
    }

    stage_->init(renderer_);

    return true;
}

void App::processEvents() {
    SDL_Event e;

    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            running_ = false;
        }
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
            running_ = false;
        }
    }
}

void App::run() {
#ifdef __EMSCRIPTEN__
    running_ = true;
    EmscriptenLoopState* state = new EmscriptenLoopState{this};
    ems_loop_state_ = static_cast<void*>(state);
    // store pointer then start main loop to avoid race
    emscripten_set_main_loop_arg(emscripten_main_loop, state, 0, 1);
#else
    running_ = true;

    double currentTime = SDL_GetTicks() / 1000.0;

    // profiling accumulators
    double profileWindowStart = currentTime;
    int profileFrames = 0;
    double totalUpdateMs = 0.0;
    double totalRenderMs = 0.0;

    while (running_) {
#ifdef __EMSCRIPTEN__
        double newTime = emscripten_get_now() / 1000.0;
#else
        double newTime = SDL_GetTicks() / 1000.0;
#endif
        double frameTime = newTime - currentTime;
        if (frameTime > 0.25) frameTime = 0.25; // avoid spiral of death on hitches

        currentTime = newTime;

        processEvents();

        // single variable-step update per frame
        double updateStart = SDL_GetTicks() / 1000.0;

        if (stage_) {
            stage_->tick(static_cast<float>(frameTime));
        }

        double updateEnd = SDL_GetTicks() / 1000.0;
        double updateMs = (updateEnd - updateStart) * 1000.0;
        totalUpdateMs += updateMs;

        // render once per loop
        double renderStart = SDL_GetTicks() / 1000.0;

        if (renderer_) {
            SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
            SDL_RenderClear(renderer_);

            if (stage_) {
                stage_->draw(renderer_);
            }

            SDL_RenderPresent(renderer_);
        }

        double renderEnd = SDL_GetTicks() / 1000.0;
        double renderMs = (renderEnd - renderStart) * 1000.0;
        totalRenderMs += renderMs;

        profileFrames++;
#ifdef __EMSCRIPTEN__
        double nowSec = emscripten_get_now() / 1000.0;
#else
        double nowSec = SDL_GetTicks() / 1000.0;
#endif

        // Log performance once per second
        if (nowSec - profileWindowStart >= 1.0) {
            double elapsed = nowSec - profileWindowStart;
            double fps = (elapsed > 0.0) ? (static_cast<double>(profileFrames) / elapsed) : 0.0;
            double avgUpdate = (profileFrames > 0) ? (totalUpdateMs / profileFrames) : 0.0;
            double avgRender = (profileFrames > 0) ? (totalRenderMs / profileFrames) : 0.0;
            SDL_Log("Perf: FPS=%.1f update=%.2fms render=%.2fms frames=%d", fps, avgUpdate, avgRender, profileFrames);
            std::printf("Perf: FPS=%.1f update=%.2fms render=%.2fms frames=%d\n", fps, avgUpdate, avgRender, profileFrames);

            if (stage_) {
                stage_->onPerf(fps, avgUpdate, avgRender);
            }

            profileWindowStart = nowSec;
            profileFrames = 0;
            totalUpdateMs = 0.0;
            totalRenderMs = 0.0;
        }

        SDL_Delay(1);
    }
#endif
}

void App::stop() {
#ifdef __EMSCRIPTEN__
    running_ = false;
    if (ems_loop_state_) {
        emscripten_cancel_main_loop();
        emscripten_async_call(delete_state, ems_loop_state_, 0);
        ems_loop_state_ = nullptr;
    }
#else
    running_ = false;
#endif
}

bool App::isRunning() const { return running_; }

// Implement emsLoopIteration now
void App::emsLoopIteration() {
#ifdef __EMSCRIPTEN__
    double newTime = emscripten_get_now() / 1000.0;
#else
    double newTime = SDL_GetTicks() / 1000.0;
#endif
    double frameTime = 0.0;
    if (ems_last_time_ != 0.0) frameTime = newTime - ems_last_time_;
    if (frameTime > 0.25) frameTime = 0.25;
    ems_last_time_ = newTime;

    processEvents();

    double updateStart = SDL_GetTicks() / 1000.0;
    if (stage_) stage_->tick(static_cast<float>(frameTime));
    double updateEnd = SDL_GetTicks() / 1000.0;
    double updateMs = (updateEnd - updateStart) * 1000.0;
    ems_totalUpdateMs_ += updateMs;

    double renderStart = SDL_GetTicks() / 1000.0;
    if (renderer_) {
        SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
        SDL_RenderClear(renderer_);
        if (stage_) stage_->draw(renderer_);
        SDL_RenderPresent(renderer_);
    }
    double renderEnd = SDL_GetTicks() / 1000.0;
    double renderMs = (renderEnd - renderStart) * 1000.0;
    ems_totalRenderMs_ += renderMs;

    ems_profileFrames_++;
#ifdef __EMSCRIPTEN__
    double nowSec = emscripten_get_now() / 1000.0;
#else
    double nowSec = SDL_GetTicks() / 1000.0;
#endif
    if (ems_profileWindowStart_ == 0.0) ems_profileWindowStart_ = nowSec;
    if (nowSec - ems_profileWindowStart_ >= 1.0) {
        double elapsed = nowSec - ems_profileWindowStart_;
        double fps = (elapsed > 0.0) ? (static_cast<double>(ems_profileFrames_) / elapsed) : 0.0;
        double avgUpdate = (ems_profileFrames_ > 0) ? (ems_totalUpdateMs_ / ems_profileFrames_) : 0.0;
        double avgRender = (ems_profileFrames_ > 0) ? (ems_totalRenderMs_ / ems_profileFrames_) : 0.0;
        SDL_Log("Perf: FPS=%.1f update=%.2fms render=%.2fms frames=%d", fps, avgUpdate, avgRender, ems_profileFrames_);
        std::printf("Perf: FPS=%.1f update=%.2fms render=%.2fms frames=%d\n", fps, avgUpdate, avgRender, ems_profileFrames_);
        if (stage_) stage_->onPerf(fps, avgUpdate, avgRender);
        ems_profileWindowStart_ = nowSec;
        ems_profileFrames_ = 0;
        ems_totalUpdateMs_ = 0.0;
        ems_totalRenderMs_ = 0.0;
    }
}
