#include "EventBase.h"

EventBase::eEventType EventBase::determineType(YAML::Node node){

    if (node["keyboard"].IsDefined()) return eEventType::eKeyboard;
    if (node["mouse"].IsDefined()) return eEventType::eMouse;
    if (node["touchpad"].IsDefined()) return eEventType::eTouchpad;
    if (node["touchscreen"].IsDefined()) return eEventType::eTouchscreen;
    if (node["dbus"].IsDefined()) return eEventType::eDBus;
    if (node["gamepad"].IsDefined()) return eEventType::eGamepad;

    return eEventType::eUnknown;
}