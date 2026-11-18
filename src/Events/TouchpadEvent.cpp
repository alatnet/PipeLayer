#include "TouchpadEvent.h"

#include <QStringList>

#include "../EnumUtils.h"
#include "EventUtils.h"

void TouchpadEvent::deserialize(YAML::Node nodeIn){
    YAML::Node node = nodeIn["touchpad"];

    this->reset();

    ENUM_OPT(name, name, PipeLayer::eTouchpadButton)

    if (node["touch"].IsDefined()){
        touch = TouchscreenEvent::TouchMotion();
        touch.value().deserialize(node["touch"]);
    }
}

YAML::Node TouchpadEvent::serialize(){
    YAML::Node ret;

    if (name) ret["name"] = magic_enum::enum_name(name.value());
    if (touch) ret["touch"] = touch.value().serialize();

    return ret;
}

QString TouchpadEvent::toString(){
    QStringList ret = {};
    if(this->name){
        QString s;
        s += magic_enum::enum_name(this->name.value());
        ret << s;
    }
    if(this->touch){
        ret << "Touch";

        if(this->touch->region){
            QString s;
            s += magic_enum::enum_name(this->touch->region.value());
            ret << s;
        }
        if(this->touch->speed_pps) ret << QString::number(this->touch->speed_pps.value());
    }

    return ret.join(", ");
}

void TouchpadEvent::copy(EventBase* event){
    if (event->getEventType() != eEventType::eTouchpad) return;
    TouchpadEvent* e = static_cast<TouchpadEvent*>(event);

    if (e == nullptr) return;

    this->reset();

    if (e->name) this->name = e->name;

    if (e->touch){
        this->touch = TouchscreenEvent::TouchMotion();
        if (e->touch->region) this->touch->region = e->touch->region;
        if (e->touch->speed_pps) this->touch->speed_pps = e->touch->speed_pps;
    }
}

void TouchpadEvent::copy(EventBase& event){
    if (event.getEventType() != eEventType::eTouchpad) return;
    TouchpadEvent& e = static_cast<TouchpadEvent&>(event);

    this->reset();

    if (e.name) this->name = e.name;

    if (e.touch){
        this->touch = TouchscreenEvent::TouchMotion();
        if (e.touch->region) this->touch->region = e.touch->region;
        if (e.touch->speed_pps) this->touch->speed_pps = e.touch->speed_pps;
    }
}

bool TouchpadEvent::operator==(EventBase* event){
    if (event->getEventType() != eEventType::eTouchpad) return false;
    TouchpadEvent* e = static_cast<TouchpadEvent*>(event);

    if (e == nullptr) return false;

    TopCheckP(name)
        if (this->name.value() != e->name.value()) return false;

    TopCheckP(touch){
        EntryCheckP(touch, region);
        EntryCheckP(touch, speed_pps);
    }

    return true;
}

bool TouchpadEvent::operator==(EventBase& event){
    if (event.getEventType() != eEventType::eTouchpad) return false;
    TouchpadEvent& e = static_cast<TouchpadEvent&>(event);

    TopCheckR(name)
        if (this->name.value() != e.name.value()) return false;

    TopCheckR(touch){
        EntryCheckR(touch, region);
        EntryCheckR(touch, speed_pps);
    }

    return true;
}

void TouchpadEvent::reset(){
    this->name = std::nullopt;
    this->touch = std::nullopt;
}

bool TouchpadEvent::isValid(){
    if (name.has_value() && name.value() == PipeLayer::eTouchpadButton::SIZE) return false;
    if (touch.has_value() && !touch.value().isValid()) return false;
    return !this->isEmpty();
}

bool TouchpadEvent::isEmpty(){
    return (!name.has_value() && !touch.has_value());
}