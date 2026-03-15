//
// Created by Ozgur Cimen on 3.03.2026.
//

#ifndef ENGINE_DISPLAYOBJECT_H
#define ENGINE_DISPLAYOBJECT_H

#include <SDL.h>

#include "../event/EventDispatcher.h"

class DisplayObject : public EventDispatcher{
public:
    DisplayObject() = default;

    virtual ~DisplayObject() = default;

    virtual void draw(SDL_Renderer *renderer) { (void) renderer; }
    virtual void tick(const float dt) { (void) dt; }

    virtual void setPosition(float x, float y) {
        x_ = x;
        y_ = y;
    }

    virtual void getPosition(float &x, float &y) const {
        x = x_;
        y = y_;
    }

    [[nodiscard]] virtual float getX() const { return x_; }
    [[nodiscard]] virtual float getY() const { return y_; }

    virtual void setRotation(const float angelRadians) { rotationRadians_ = angelRadians; }
    [[nodiscard]] virtual float getRotation() const { return rotationRadians_; }

    [[nodiscard]] DisplayObject *parent() const { return parent_; }
    void setParent(DisplayObject *p) { parent_ = p; }


    virtual bool isBatched() const { return batched_flag_; }
    virtual void setBatchedFlag(bool v) { batched_flag_ = v; }

protected:
    float x_ = 0.0f;
    float y_ = 0.0f;
    bool batched_flag_ = false;
    float rotationRadians_ = 0.0f;

private:
    DisplayObject *parent_ = nullptr;
};

#endif // ENGINE_DISPLAYOBJECT_H
