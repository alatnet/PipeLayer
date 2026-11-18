#ifndef GAMEPADEVENT_H
#define GAMEPADEVENT_H

#include <optional>

#include "../Enums.h"
#include "EventBase.h"

class GamepadEvent : public EventBase {
public:
    class Axis : public YAMLSerializable {
    public:
        PipeLayer::eGamepadAxis name = PipeLayer::eGamepadAxis::SIZE;
        std::optional<PipeLayer::eGamepadAxisDirection> direction;
        std::optional<float> deadzone;

    public:
        bool isValid();

    public:
        void deserialize(YAML::Node node);
        YAML::Node serialize();
    };

    class Trigger : public YAMLSerializable {
    public:
        PipeLayer::eGamepadTrigger name = PipeLayer::eGamepadTrigger::SIZE;
        std::optional<float> deadzone;

    public:
        bool isValid();

    public:
        void deserialize(YAML::Node node);
        YAML::Node serialize();
    };

    class Dial : public YAMLSerializable {
    public:
        PipeLayer::eGamepadDial name = PipeLayer::eGamepadDial::SIZE;
        std::optional<PipeLayer::eGamepadDialDirection> direction;

    public:
        bool isValid();

    public:
        void deserialize(YAML::Node node);
        YAML::Node serialize();
    };

    class Gyro : public YAMLSerializable {
    public:
        PipeLayer::eGamepadGyro name = PipeLayer::eGamepadGyro::SIZE;
        std::optional<PipeLayer::eGamepadGyroDirection> direction;
        std::optional<float> deadzone;
        std::optional<PipeLayer::eGamepadGyroAxis> axis;

    public:
        bool isValid();

    public:
        void deserialize(YAML::Node node);
        YAML::Node serialize();
    };

public:
    std::optional<Axis> axis;
    std::optional<Gyro> gyro;
    std::optional<Trigger> trigger;
    std::optional<Dial> dial;
    std::optional<PipeLayer::eGamepadButton> button;

public:
    eEventType getEventType(){ return eEventType::eGamepad; }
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

#endif // GAMEPADEVENT_H
