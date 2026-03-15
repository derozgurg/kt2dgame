#pragma once
#include <cstdint>

using EventId = uint32_t;

namespace EventType {
    constexpr EventId NONE        = 0;
    constexpr EventId ENTER_FRAME = 1;
    constexpr EventId EXIT_FRAME  = 2;
    constexpr EventId MOUSE_DOWN  = 3;
    constexpr EventId MOUSE_UP    = 4;
    constexpr EventId MOUSE_MOVE  = 5;
    constexpr EventId KEY_DOWN    = 6;
    constexpr EventId KEY_UP      = 7;
}