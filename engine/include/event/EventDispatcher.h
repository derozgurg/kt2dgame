#pragma once
#include <vector>
#include <unordered_map>
#include <functional>
#include <ranges>
#include "Event.h"

class EventDispatcher {
public:
    using Listener = std::function<void(const Event&)>;

    int addEventListener(EventId type, Listener listener)
    {
        int id = nextId++;
        listeners[type].emplace_back(id, std::move(listener));
        return id;
    }

    void removeEventListener(EventId type, int id)
    {
        const auto it = listeners.find(type);

        if (it == listeners.end()) {
            return;
        }

        auto& vec = it->second;
        std::erase_if(vec, [id](const auto& pair){ return pair.first == id; });

        if (vec.empty()) {
            listeners.erase(it);
        }
    }

    void dispatchEvent(const Event& event)
    {
        const auto it = listeners.find(event.type);

        if (it == listeners.end()) {
            return;
        }

        auto copy = it->second;

        for (auto &val: copy | std::views::values)
        {
            val(event);
        }
    }

private:
    int nextId = 1;
    std::unordered_map<EventId, std::vector<std::pair<int, Listener>>> listeners;
};