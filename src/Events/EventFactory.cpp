#include "EventFactory.h"

#include "KeyboardEvent.h"
#include "MouseEvent.h"
#include "TouchpadEvent.h"
#include "TouchscreenEvent.h"
#include "DBusEvent.h"
#include "GamepadEvent.h"

EventBase* EventFactory::createEvent(EventBase::eEventType type){

    switch (type){
    case EventBase::eEventType::eKeyboard:
        return new KeyboardEvent();
    case EventBase::eEventType::eMouse:
        return new MouseEvent();
    case EventBase::eEventType::eTouchpad:
        return new TouchpadEvent();
    case EventBase::eEventType::eTouchscreen:
        return new TouchscreenEvent();
    case EventBase::eEventType::eDBus:
        return new DBusEvent();
    case EventBase::eEventType::eGamepad:
        return new GamepadEvent();
    case EventBase::eEventType::eUnknown:
        return nullptr;
    }

    return nullptr;
}