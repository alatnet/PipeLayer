#include "MouseEvent.h"

#include <QStringList>

#include "../EnumUtils.h"
#include "EventUtils.h"

bool MouseEvent::MouseMotion::isValid(){
    if (direction.has_value())
        if (direction.value() == PipeLayer::eMouseMotion::SIZE) return false;
    return true;
}

void MouseEvent::MouseMotion::deserialize(YAML::Node node){
    direction = std::nullopt;
    speed_pps = std::nullopt;

    ENUM_OPT(direction, direction, PipeLayer::eMouseMotion);
    if (node["speed_pps"].IsDefined()) speed_pps = node["speed_pps"].as<uint>();
}

YAML::Node MouseEvent::MouseMotion::serialize(){
    YAML::Node ret;
    if (direction) ret["direction"] = magic_enum::enum_name(direction.value());
    if (speed_pps) ret["speed_pps"] = speed_pps.value();
    return ret;
}

void MouseEvent::deserialize(YAML::Node nodeIn){
    YAML::Node node = nodeIn["mouse"];

    this->reset();

    if (node["motion"].IsDefined()){
        motion = MouseMotion();
        motion.value().deserialize(node["motion"]);
    }

    ENUM_OPT(button, button, PipeLayer::eMouseButton);
}

YAML::Node MouseEvent::serialize(){
    YAML::Node ret;

    if (motion) ret["mouse"]["motion"] = motion.value().serialize();
    if (button) ret["mouse"]["button"] = magic_enum::enum_name(button.value());

    return ret;
}

QString MouseEvent::toString(){
    QStringList ret = {};
    if (this->button){
        QString s;
        s += magic_enum::enum_name(this->button.value());
        ret << s;
    }
    if (this->motion){
        ret << "Motion";

        if (this->motion->direction){
            QString s;
            s += magic_enum::enum_name(this->motion->direction.value());
            ret << s;
        }
        if (this->motion->speed_pps) ret << QString::number(this->motion->speed_pps.value());
    }

    return ret.join(", ");
}

void MouseEvent::copy(EventBase* event){
    if (event->getEventType() != eEventType::eMouse) return;
    MouseEvent* e = static_cast<MouseEvent*>(event);

    if (e == nullptr) return;

    this->reset();

    if (e->motion){
        this->motion = MouseMotion();
        if (e->motion->direction) this->motion->direction = e->motion->direction;
        if (e->motion->speed_pps) this->motion->speed_pps = e->motion->speed_pps;
    }

    if (e->button) this->button = e->button;
}

void MouseEvent::copy(EventBase& event){
    if (event.getEventType() != eEventType::eMouse) return;
    MouseEvent& e = static_cast<MouseEvent&>(event);

    this->reset();

    if (e.motion){
        this->motion = MouseMotion();
        if (e.motion->direction) this->motion->direction = e.motion->direction;
        if (e.motion->speed_pps) this->motion->speed_pps = e.motion->speed_pps;
    }

    if (e.button) this->button = e.button;
}

bool MouseEvent::operator==(EventBase* event){
    if (event->getEventType() != eEventType::eMouse) return false;
    MouseEvent* e = static_cast<MouseEvent*>(event);

    if (e == nullptr) return false;

    TopCheckP(motion){
        EntryCheckP(motion, direction);
        EntryCheckP(motion, speed_pps);
    }

    TopCheckP(button)
        if (this->button.value() != e->button.value()) return false;

    return true;
}

bool MouseEvent::operator==(EventBase& event){
    if (event.getEventType() != eEventType::eMouse) return false;
    MouseEvent& e = static_cast<MouseEvent&>(event);

    TopCheckR(motion){
        EntryCheckR(motion, direction);
        EntryCheckR(motion, speed_pps);
    }

    TopCheckR(button)
        if (this->button.value() != e.button.value()) return false;

    return true;
}

void MouseEvent::reset(){
    this->motion = std::nullopt;
    this->button = std::nullopt;
}

bool MouseEvent::isValid(){
    if (motion.has_value() && !motion.value().isValid()) return false;
    if (button.has_value() && button.value() == PipeLayer::eMouseButton::SIZE) return false;
    return !this->isEmpty();
}

bool MouseEvent::isEmpty(){
    return !motion.has_value() && !button.has_value();
}