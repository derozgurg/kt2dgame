#include "display/Stage.h"

Stage::Stage() noexcept = default;

Stage::~Stage() noexcept = default;

void Stage::init(SDL_Renderer *renderer) {
    renderer_ = renderer;
}