#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "display/Stage.h"
#include <SDL.h>
#include <vector>
#include <random>
#include <memory>

class Line;

class Game : public Stage {
public:
    Game();
    void init(SDL_Renderer* renderer) override;
private:
    std::mt19937 rng_;

    float screen_w_ = 0.0f;
    float screen_h_ = 0.0f;

    Container* container_ = nullptr;
    size_t particle_capacity_ = 0;
    size_t active_count_ = 0;
    float render_ms_avg_ = 0.0f;

    size_t spawn_remaining_ = 0;
    size_t spawn_per_frame_ = 0;

    float lineAngle_ = 0.0f;
    float lineAngularSpeed_ = 0.8f;
};

#endif