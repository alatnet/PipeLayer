#include "TouchscreenEvent.h"

#include <QStringList>

#include "../EnumUtils.h"
#include "EventUtils.h"

#include <string>
#include <algorithm>

bool TouchscreenEvent::TouchMotion::isValid(){
    if (region)
        if (region.value() == PipeLayer::eTouchMotion::SIZE) return false;
    return true;
}

void TouchscreenEvent::TouchMotion::deserialize(YAML::Node node){
    region = std::nullopt;
    speed_pps = std::nullopt;

    if (node["region"].IsDefined()){
        std::string val = node["region"].as<std::string>();
        std::replace(val.begin(), val.end(), '-', '_'); //replace dashes with underscores
        auto eVal = magic_enum::enum_cast<PipeLayer::eTouchMotion>(val);
        if (eVal.has_value()) region = eVal.value();
    }

    if (node["speed_pps"].IsDefined()) speed_pps = node["speed_pps"].as<uint>();
}

YAML::Node TouchscreenEvent::TouchMotion::serialize(){
    YAML::Node ret;

    if (region){
        std::string val = std::string(magic_enum::enum_name(region.value()));
        std::replace(val.begin(), val.end(), '_', '-'); //replace underscores with dashes
        ret["region"] = val;
    }
    if (speed_pps) ret["speed_pps"] = speed_pps.value();

    return ret;
}

void TouchscreenEvent::deserialize(YAML::Node nodeIn){
    YAML::Node node = nodeIn["touchscreen"];

    this->reset();

    ENUM_OPT(button, button, PipeLayer::eTouch)

    if (node["motion"].IsDefined()){
        motion = TouchMotion();
        motion.value().deserialize(node["motion"]);
    }
}

YAML::Node TouchscreenEvent::serialize(){
    YAML::Node ret;

    if (motion) ret["touchscreen"]["motion"] = motion.value().serialize();
    if (button) ret["touchscreen"]["button"] = magic_enum::enum_name(button.value());

    return ret;
}

QString TouchscreenEvent::toString(){
    QStringList ret = {};
    if(this->button){
        QString s;
        s += magic_enum::enum_name(this->button.value());
        ret << s;
    }
    if(this->motion){
        ret << "Motion";

        if(this->motion->region){
            QString s;
            s += magic_enum::enum_name(this->motion->region.value());
            ret << s;
        }
        if(this->motion->speed_pps) ret << QString::number(this->motion->speed_pps.value());
    }

    return ret.join(", ");
}

void TouchscreenEvent::copy(EventBase* event){
    if (event->getEventType() != eEventType::eTouchscreen) return;
    TouchscreenEvent* e = static_cast<TouchscreenEvent*>(event);

    if (e == nullptr) return;

    this->reset();

    if (e->motion){
        this->motion = TouchMotion();
        if (e->motion->region) this->motion->region = e->motion->region;
        if (e->motion->speed_pps) this->motion->speed_pps = e->motion->speed_pps;
    }

    if (e->button) this->button = e->button;
}

void TouchscreenEvent::copy(EventBase& event){
    if (event.getEventType() != eEventType::eTouchscreen) return;
    TouchscreenEvent& e = static_cast<TouchscreenEvent&>(event);

    this->reset();

    if (e.motion){
        this->motion = TouchMotion();
        if (e.motion->region) this->motion->region = e.motion->region;
        if (e.motion->speed_pps) this->motion->speed_pps = e.motion->speed_pps;
    }

    if (e.button) this->button = e.button;
}

bool TouchscreenEvent::operator==(EventBase* event){
    if (event->getEventType() != eEventType::eTouchscreen) return false;
    TouchscreenEvent* e = static_cast<TouchscreenEvent*>(event);

    if (e == nullptr) return false;

    TopCheckP(motion){
        EntryCheckP(motion, region);
        EntryCheckP(motion, speed_pps);
    }

    TopCheckP(button) if (this->button.value() != e->button.value()) return false;

    return true;
}

bool TouchscreenEvent::operator==(EventBase& event){
    if (event.getEventType() != eEventType::eTouchscreen) return false;
    TouchscreenEvent& e = static_cast<TouchscreenEvent&>(event);

    TopCheckR(motion){
        EntryCheckR(motion, region);
        EntryCheckR(motion, speed_pps);
    }

    TopCheckR(button) if (this->button.value() != e.button.value()) return false;

    return true;
}

void TouchscreenEvent::reset(){
    this->motion = std::nullopt;
    this->button = std::nullopt;
}

bool TouchscreenEvent::isValid(){
    if (motion && !motion.value().isValid()) return false;
    if (button && button.value() == PipeLayer::eTouch::SIZE) return false;
    return !this->isEmpty();
}

bool TouchscreenEvent::isEmpty(){
    return (!motion.has_value() && !button.has_value());
}