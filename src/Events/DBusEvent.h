#ifndef DBUSEVENT_H
#define DBUSEVENT_H

#include <QString>

#include "EventBase.h"

class DBusEvent : public EventBase {
public:
    QString dbus = "";

public:
    eEventType getEventType(){ return eEventType::eDBus; }
    QString toString(){ return this->dbus; }
    void reset() { this->dbus = ""; }
    bool isValid() { return !this->dbus.isEmpty(); }
    bool isEmpty(){ return this->dbus.isEmpty(); }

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

#endif // DBUSEVENT_H
