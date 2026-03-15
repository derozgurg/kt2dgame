#include "EventType.h"

struct Event {
    EventId type;
    void* data;

    Event(EventId t, void* d) : type(t), data(d) {}
};
