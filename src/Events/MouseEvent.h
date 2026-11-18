#ifndef MOUSEEVENT_H
#define MOUSEEVENT_H

#include <optional>

#include "EventBase.h"

#include "../Enums.h"

class MouseEvent : public EventBase{
public:
    class MouseMotion : public YAMLSerializable {
    public:
        std::optional<PipeLayer::eMouseMotion> direction;
        std::optional<uint> speed_pps;

    public:
        bool isValid();

    public:
        void deserialize(YAML::Node node);
        YAML::Node serialize();
    };
public:
    std::optional<MouseMotion> motion;
    std::optional<PipeLayer::eMouseButton> button;

public:
    eEventType getEventType(){ return eEventType::eMouse; }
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

#endif // MOUSEEVENT_H
