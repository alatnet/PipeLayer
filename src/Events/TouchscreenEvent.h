#ifndef TOUCHSCREENEVENT_H
#define TOUCHSCREENEVENT_H

#include <optional>

#include "../Enums.h"

#include "EventBase.h"

class TouchscreenEvent : public EventBase
{
public:
    class TouchMotion : public YAMLSerializable {
    public:
        std::optional<PipeLayer::eTouchMotion> region;
        std::optional<uint> speed_pps;

    public:
        bool isValid();

    public:
        void deserialize(YAML::Node node);
        YAML::Node serialize();
    };

public:
    std::optional<TouchMotion> motion;
    std::optional<PipeLayer::eTouch> button;

public:
    eEventType getEventType(){ return eEventType::eTouchscreen; }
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

#endif // TOUCHSCREENEVENT_H
