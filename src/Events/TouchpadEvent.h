#ifndef TOUCHPADEVENT_H
#define TOUCHPADEVENT_H

#include <optional>

#include "../Enums.h"

#include "EventBase.h"

#include "TouchscreenEvent.h"

class TouchpadEvent : public EventBase {
public:
    std::optional<PipeLayer::eTouchpadButton> name;
    std::optional<TouchscreenEvent::TouchMotion> touch;

public:
    eEventType getEventType(){ return eEventType::eTouchpad; }
    QString toString();
    void reset();
    bool isValid();
    bool isEmpty();

public:
    void copy(EventBase* event);
    void copy(EventBase& event);

public:
    bool operator==(EventBase* event);
    bool operator==(EventBase& event);

public:
    void deserialize(YAML::Node node);
    YAML::Node serialize();
};

#endif // TOUCHPADEVENT_H
