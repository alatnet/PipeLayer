#ifndef EVENTBASE_H
#define EVENTBASE_H

#include <QString>

#include "../YAMLSerializable.h"

class EventBase : public YAMLSerializable {
public:
    enum class eEventType {
        eKeyboard,
        eMouse,
        eTouchpad,
        eTouchscreen,
        eDBus,
        eGamepad,
        eUnknown
    };

public:
    virtual eEventType getEventType() = 0;
    virtual QString toString() = 0;
    virtual void reset() = 0;
    virtual bool isValid() = 0;
    virtual bool isEmpty() = 0;

public:
    virtual void copy(EventBase* event) = 0;
    virtual void copy(EventBase& event) = 0;

public:
    virtual bool operator==(EventBase* event) = 0;
    virtual bool operator==(EventBase& event) = 0;

public:
    static eEventType determineType(YAML::Node node);
};

#endif // EVENTBASE_H
