#ifndef KEYBOARDEVENT_H
#define KEYBOARDEVENT_H

#include "../Enums.h"

#include "EventBase.h"

class KeyboardEvent : public EventBase {
public:
    PipeLayer::eKeyboard key = PipeLayer::eKeyboard::SIZE;

public:
    eEventType getEventType(){ return eEventType::eKeyboard; }
    QString toString(){ return QString("" + magic_enum::enum_name(this->key));}
    void reset() { this->key = PipeLayer::eKeyboard::SIZE; }
    bool isValid() { return this->key != PipeLayer::eKeyboard::SIZE; }
    bool isEmpty() { return !this->isValid(); }

public:
    void copy(EventBase* event);
    void copy(EventBase& event);

public:
    bool operator==(EventBase* event);
    bool operator==(EventBase& event);

public:
    bool operator==(PipeLayer::eKeyboard key){ return this->key == key; }

public:
    void deserialize(YAML::Node node);
    YAML::Node serialize();
};

#endif // KEYBOARDEVENT_H
