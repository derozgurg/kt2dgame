#include "display/Line.h"
#include <SDL.h>
#include <cmath>

void Line::tick(const float dt) {

}

void Line::setEndpoints(float x1, float y1, float x2, float y2) {
    base_x1_ = x1;
    base_y1_ = y1;
    base_x2_ = x2;
    base_y2_ = y2;
    x1_ = x1;
    y1_ = y1;
    x2_ = x2;
    y2_ = y2;
}

void Line::setColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    r_ = r;
    g_ = g;
    b_ = b;
    a_ = a;
}

void Line::setRotation(const float angleRadians) {
    rotationRadians_ = angleRadians;

    const float cx = (base_x1_ + base_x2_) * 0.5f;
    const float cy = (base_y1_ + base_y2_) * 0.5f;

    const float hx = base_x1_ - cx;
    const float hy = base_y1_ - cy;

    const float c = std::cos(rotationRadians_);
    const float s = std::sin(rotationRadians_);

    const float rx = hx * c - hy * s;
    const float ry = hx * s + hy * c;

    x1_ = cx + rx;
    y1_ = cy + ry;
    x2_ = cx - rx;
    y2_ = cy - ry;
}

void Line::setPosition(const float cx, const float cy) {
    const float old_cx = (base_x1_ + base_x2_) * 0.5f;
    const float old_cy = (base_y1_ + base_y2_) * 0.5f;
    const float dx = cx - old_cx;
    const float dy = cy - old_cy;

    base_x1_ += dx;
    base_y1_ += dy;
    base_x2_ += dx;
    base_y2_ += dy;

    x1_ += dx;
    y1_ += dy;
    x2_ += dx;
    y2_ += dy;
}

void Line::draw(SDL_Renderer* renderer) {
    if (!renderer) return;

    for (const DisplayObject *p = parent(); p != nullptr; p = p->parent()) {
        if (p->isBatched()) return;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    if (thickness_ <= 1) {
        SDL_SetRenderDrawColor(renderer, r_, g_, b_, a_);
        SDL_RenderDrawLineF(renderer, x1_, y1_, x2_, y2_);
        return;
    }

    const float dx = x2_ - x1_;
    const float dy = y2_ - y1_;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len == 0.0f) return;

    const float nx = -dy / len;
    const float ny = dx / len;

    int samples = static_cast<int>(std::ceil(thickness_ * 3.0f));
    if (samples < 6) samples = 6;

    const float half = static_cast<float>(thickness_) * 0.5f;

    for (int i = 0; i < samples; ++i) {
        const float t = (static_cast<float>(i) + 0.5f) / static_cast<float>(samples);
        const float offset = (t - 0.5f) * (2.0f * half);

        const float distFromCenter = std::fabs(offset);
        float norm = half > 0.0f ? distFromCenter / half : 0.0f;
        if (norm > 1.0f) norm = 1.0f;

        float falloff = 1.0f - norm;
        falloff *= falloff;
        const float maxCenter = 0.6f;
        if (falloff > maxCenter) falloff = maxCenter;

        const float overallScale = 0.9f;
        const float effective = falloff * overallScale;
        if (effective <= 0.0f) continue;

        const Uint8 alpha = static_cast<Uint8>(static_cast<float>(a_) * effective);
        if (alpha == 0) continue;

        const float ox = nx * offset;
        const float oy = ny * offset;

        SDL_SetRenderDrawColor(renderer, r_, g_, b_, alpha);
        SDL_RenderDrawLineF(renderer, x1_ + ox, y1_ + oy, x2_ + ox, y2_ + oy);
    }
}
