//
// Created by Ozgur Cimen on 3.03.2026.
//

#include "display/Container.h"

#include <iostream>

#include "event/EventType.h"

void Container::addChild(std::unique_ptr<DisplayObject> child) {
    if (!child) {
        return;
    }

    child->setParent(this);
    children_.push_back(std::move(child));
}

std::unique_ptr<DisplayObject> Container::removeChild(DisplayObject *child) {
    if (!child) {
        return nullptr;
    }

    for (size_t i = 0; i < children_.size(); ++i) {
        if (children_[i].get() == child) {
            children_[i]->setParent(nullptr);
            std::unique_ptr<DisplayObject> out = std::move(children_[i]);
            using diff_t = std::vector<std::unique_ptr<DisplayObject>>::difference_type;
            auto it = children_.begin() + static_cast<diff_t>(i);
            children_.erase(it);

            return out;
        }
    }

    return nullptr;
}

void Container::tick(const float dt) {
    for (auto &c: children_) {
        if (c) {
            c->tick(dt);
        }
    }

    Event e(EventType::ENTER_FRAME, const_cast<float*>(&dt));
    dispatchEvent(e);
}

void Container::draw(SDL_Renderer *renderer) {
    for (auto &c: children_) {
        if (c) {
            c->draw(renderer);
        }
    }
}

DisplayObject *Container::childAt(const size_t idx) const {
    if (idx >= children_.size()) {
        return nullptr;
    }

    return children_[idx].get();
}