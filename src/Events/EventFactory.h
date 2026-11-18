#ifndef EVENTFACTORY_H
#define EVENTFACTORY_H

#include "EventBase.h"

class EventFactory {
public:
    static EventBase* createEvent(EventBase::eEventType type);
};

#endif // EVENTFACTORY_H
