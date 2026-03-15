#include "Game.h"
#include "display/Line.h"
#include "settings.h"
#include <SDL.h>
#include <cmath>
#include <cstdio>

/**
 *
 */
Game::Game() = default;

void Game::init(SDL_Renderer *renderer) {
    Stage::init(renderer);

    if (renderer_) {
        int w = 0;
        int h = 0;
        SDL_GetRendererOutputSize(renderer_, &w, &h);
        if (w > 0 && h > 0) {
            screen_w_ = static_cast<float>(w);
            screen_h_ = static_cast<float>(h);
        } else {
            screen_w_ = static_cast<float>(game::config::WINDOW_WIDTH);
            screen_h_ = static_cast<float>(game::config::WINDOW_HEIGHT);
        }
    } else {
        screen_w_ = static_cast<float>(game::config::WINDOW_WIDTH);
        screen_h_ = static_cast<float>(game::config::WINDOW_HEIGHT);
    }

    printf("Game::init() - Screen dimensions: %.0f x %.0f\n", screen_w_, screen_h_);

    container_ = createChild<Container>();

    auto line = std::make_unique<Line>(0.0f, 0.0f, screen_w_, screen_h_, 255, 255, 255, 255, 2);
    container_->addChild(std::move(line));

    lineAngle_ = 0.0f;

    printf("Initial spawn complete: %zu particles created\n", particle_capacity_);

    addEventListener(EventType::ENTER_FRAME, [this](const Event &e) {
        if (!container_) {
            return;
        }

        if (e.data == nullptr) {
            return;
        }

        const float dt = *static_cast<float *>(e.data);

        const auto count = container_->childCount();

        for (size_t i = 0; i < count; ++i) {
            if (const auto child = container_->childAt(i)) {
                if (const auto line = dynamic_cast<Line *>(child)) {
                    lineAngle_ += lineAngularSpeed_ * dt;

                    const float twoPi = 6.28318530717958647692f;
                    if (lineAngle_ > twoPi) {
                        lineAngle_ -= twoPi;
                    }

                    line->setRotation(lineAngle_);
                }
            }
        }
    });
}
