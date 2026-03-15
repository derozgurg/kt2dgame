#ifndef ENGINE_LINE_H
#define ENGINE_LINE_H

#include "DisplayObject.h"
#include <SDL.h>

class Line : public DisplayObject {
public:
    inline Line(float x1 = 0.0f, float y1 = 0.0f, float x2 = 0.0f, float y2 = 0.0f,
         Uint8 r = 255, Uint8 g = 255, Uint8 b = 255, Uint8 a = 255, int thickness = 1) noexcept
        : x1_(x1), y1_(y1), x2_(x2), y2_(y2),
          r_(r), g_(g), b_(b), a_(a), thickness_(thickness),
          base_x1_(x1), base_y1_(y1), base_x2_(x2), base_y2_(y2) {}

    ~Line() noexcept override = default;

    void draw(SDL_Renderer* renderer) override;
    void tick(float dt) override;

    void setEndpoints(float x1, float y1, float x2, float y2);
    void setColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a);
    void setThickness(int t) { thickness_ = t; }
    void setRotation(float angleRadians) override;
    void setPosition(float cx, float cy) override;

private:
    float x1_;
    float y1_;
    float x2_;
    float y2_;
    Uint8 r_;
    Uint8 g_;
    Uint8 b_;
    Uint8 a_;
    int thickness_;
    float base_x1_ = 0.0f;
    float base_y1_ = 0.0f;
    float base_x2_ = 0.0f;
    float base_y2_ = 0.0f;
};

#endif // ENGINE_LINE_H

