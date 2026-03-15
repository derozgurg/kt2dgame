#ifndef ENGINE_STAGE_H
#define ENGINE_STAGE_H

#include "display/Container.h"

class Stage : public Container {
public:
    Stage() noexcept;

    ~Stage() noexcept override;

    virtual void onPerf(double fps, double updateMs, double renderMs) { (void)fps; (void)updateMs; (void)renderMs; }
    virtual void init(SDL_Renderer* renderer);
protected:
    SDL_Renderer* renderer_ = nullptr;
};

#endif // ENGINE_STAGE_H
