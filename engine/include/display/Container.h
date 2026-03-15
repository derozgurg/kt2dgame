//
// Created by Ozgur Cimen on 3.03.2026.
//

#ifndef ENGINE_CONTAINER_H
#define ENGINE_CONTAINER_H

#include "DisplayObject.h"
#include <vector>
#include <algorithm>
#include <memory>

class Container : public DisplayObject {
public:
    Container() noexcept = default;

    ~Container() noexcept override = default;

    [[nodiscard]] size_t childCount() const { return children_.size(); }

    void addChild(std::unique_ptr<DisplayObject> child);

    template<class T, class ... Args>
    T *createChild(Args &&... args) {
        auto child = std::make_unique<T>(std::forward<Args>(args)...);
        T *ptr = child.get();
        addChild(std::move(child));
        return ptr;
    }

    std::unique_ptr<DisplayObject> removeChild(DisplayObject *child);

    void tick(float dt) override;

    void draw(SDL_Renderer *renderer) override;

    [[nodiscard]] DisplayObject *childAt(size_t idx) const;

    std::vector<std::unique_ptr<DisplayObject> > children_;
};

#endif // ENGINE_CONTAINER_H
