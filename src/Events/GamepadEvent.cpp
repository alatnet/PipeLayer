#include "GamepadEvent.h"

#include <QStringList>

#include "../EnumUtils.h"
#include "EventUtils.h"

#include <string>
#include <algorithm>

bool GamepadEvent::Axis::isValid(){
    if (name == PipeLayer::eGamepadAxis::SIZE) return false;
    if (direction)
        if (direction.value() == PipeLayer::eGamepadAxisDirection::SIZE)
            return false;

    return true;
}

void GamepadEvent::Axis::deserialize(YAML::Node node){
    direction = std::nullopt;
    ENUM_REQ(name, name, PipeLayer::eGamepadAxis)
    ENUM_OPT(direction, direction, PipeLayer::eGamepadAxisDirection)
    if (node["deadzone"].IsDefined()) deadzone = node["deadzone"].as<float>();
}

YAML::Node GamepadEvent::Axis::serialize(){
    YAML::Node ret;
    ret["name"] = magic_enum::enum_name(name);
    if (direction) ret["direction"] = magic_enum::enum_name(direction.value());
    if (deadzone) ret["deadzone"] = deadzone.value();
    return ret;
}

bool GamepadEvent::Trigger::isValid(){
    if (name == PipeLayer::eGamepadTrigger::SIZE) return false;
    return true;
}

void GamepadEvent::Trigger::deserialize(YAML::Node node){
    deadzone = std::nullopt;
    ENUM_REQ(name, name, PipeLayer::eGamepadTrigger)
    if (node["deadzone"].IsDefined()) deadzone = node["deadzone"].as<float>();
}

YAML::Node GamepadEvent::Trigger::serialize(){
    YAML::Node ret;
    ret["name"] = magic_enum::enum_name(name);
    if (deadzone) ret["deadzone"] = deadzone.value();
    return ret;
}

bool GamepadEvent::Dial::isValid(){
    if (name == PipeLayer::eGamepadDial::SIZE) return false;
    if (direction)
        if (direction.value() == PipeLayer::eGamepadDialDirection::SIZE) return false;
    return true;
}

void GamepadEvent::Dial::deserialize(YAML::Node node){
    direction = std::nullopt;

    ENUM_REQ(name, name, PipeLayer::eGamepadDial)
    if (node["direction"].IsDefined()){
        std::string val = node["direction"].as<std::string>();
        std::replace(val.begin(), val.end(), '-', '_'); //replace dashes with underscores
        auto eVal = magic_enum::enum_cast<PipeLayer::eGamepadDialDirection>(val);
        if (eVal.has_value()) direction = eVal.value();
    }
}

YAML::Node GamepadEvent::Dial::serialize(){
    YAML::Node ret;
    ret["name"] = magic_enum::enum_name(name);
    if (direction){
        std::string val = std::string(magic_enum::enum_name(direction.value()));
        std::replace(val.begin(), val.end(), '_', '-'); //replace underscores with dashes
        ret["direction"] = val;
    }

    return ret;
}

bool GamepadEvent::Gyro::isValid(){
    if (name == PipeLayer::eGamepadGyro::SIZE) return false;
    if (direction)
        if (direction.value() == PipeLayer::eGamepadGyroDirection::SIZE) return false;
    if (axis)
        if (axis.value() == PipeLayer::eGamepadGyroAxis::SIZE) return false;
    return true;
}

void GamepadEvent::Gyro::deserialize(YAML::Node node){
    direction = std::nullopt;
    deadzone = std::nullopt;
    axis = std::nullopt;

    ENUM_REQ(name, name, PipeLayer::eGamepadGyro)
    ENUM_OPT(direction, direction, PipeLayer::eGamepadGyroDirection)
    if (node["deadzone"].IsDefined()) deadzone = node["deadzone"].as<float>();
    ENUM_OPT(axis, axis, PipeLayer::eGamepadGyroAxis)
}

YAML::Node GamepadEvent::Gyro::serialize(){
    YAML::Node ret;
    ret["name"] = magic_enum::enum_name(name);
    if (direction) ret["direction"] = magic_enum::enum_name(direction.value());
    if (deadzone) ret["deadzone"] = deadzone.value();
    if (axis) ret["axis"] = magic_enum::enum_name(axis.value());
    return ret;
}

void GamepadEvent::deserialize(YAML::Node node){
    this->reset();

    if (node["gamepad"]["axis"].IsDefined()){
        axis = Axis();
        axis.value().deserialize(node["gamepad"]["axis"]);
    }

    if (node["gamepad"]["gyro"].IsDefined()){
        gyro = Gyro();
        gyro.value().deserialize(node["gamepad"]["gyro"]);
    }

    if (node["gamepad"]["trigger"].IsDefined()){
        trigger = Trigger();
        trigger.value().deserialize(node["gamepad"]["trigger"]);
    }

    if (node["gamepad"]["dial"].IsDefined()){
        dial = Dial();
        dial.value().deserialize(node["gamepad"]["dial"]);
    }

    if (node["gamepad"]["button"].IsDefined()){
        std::string val = node["gamepad"]["button"].as<std::string>();
        auto eVal = magic_enum::enum_cast<PipeLayer::eGamepadButton>(val.c_str());

        if (eVal.has_value()) button = eVal.value();
    }
}

YAML::Node GamepadEvent::serialize(){
    YAML::Node ret;
    if (axis) ret["gamepad"]["axis"] = axis.value().serialize();
    if (gyro) ret["gamepad"]["gyro"] = gyro.value().serialize();
    if (trigger) ret["gamepad"]["trigger"] = trigger.value().serialize();
    if (dial) ret["gamepad"]["dial"] = dial.value().serialize();
    if (button) ret["gamepad"]["button"] = magic_enum::enum_name(button.value());
    return ret;
}

QString GamepadEvent::toString(){
    QStringList ret = {};
    if(this->button){
        QString s;
        s += magic_enum::enum_name(this->button.value());
        ret << s;
    }
    if(this->axis){
        ret << "Axis";
        {
            QString s;
            s += magic_enum::enum_name(this->axis->name);
            ret << s;
        }
        if(this->axis->deadzone) ret << QString::number(this->axis->deadzone.value(), 'g', 2);
        if(this->axis->direction){
            QString s;
            s += magic_enum::enum_name(this->axis->direction.value());
            ret << s;
        }
    }
    if(this->dial){
        ret << "Dial";
        {
            QString s;
            s += magic_enum::enum_name(this->dial->name);
            ret << s;
        }
        if(this->dial->direction){
            QString s;
            s += magic_enum::enum_name(this->dial->direction.value());
            ret << s;
        }
    }
    if(this->gyro){
        ret << "Gyro";
        {
            QString s;
            s += magic_enum::enum_name(this->gyro->name);
            ret << s;
        }
        if(this->gyro->axis){
            QString s;
            s += magic_enum::enum_name(this->gyro->axis.value());
            ret << s;
        }
        if(this->gyro->deadzone) ret << QString::number(this->gyro->deadzone.value(), 'g', 2);
        if(this->gyro->direction){
            QString s;
            s += magic_enum::enum_name(this->gyro->direction.value());
            ret << s;
        }
    }

    if(this->trigger){
        ret << "Trigger";
        {
            QString s;
            s += magic_enum::enum_name(this->trigger->name);
            ret << s;
        }
        if(this->trigger->deadzone) ret << QString::number(this->trigger->deadzone.value(), 'g', 2);
    }

    return ret.join(", ");
}

void GamepadEvent::copy(EventBase* event){
    if (event->getEventType() != eEventType::eGamepad) return;
    GamepadEvent* e = static_cast<GamepadEvent*>(event);
    if (e == nullptr) return;

    this->reset();

    if (e->axis){
        this->axis = Axis();
        this->axis->name = e->axis->name;
        if (e->axis->direction) this->axis->direction = e->axis->direction;
        if (e->axis->deadzone) this->axis->deadzone = e->axis->deadzone;
    }

    if (e->gyro){
        this->gyro = Gyro();
        this->gyro->name = e->gyro->name;
        if (e->gyro->direction) this->gyro->direction = e->gyro->direction;
        if (e->gyro->deadzone) this->gyro->deadzone = e->gyro->deadzone;
        if (e->gyro->axis) this->gyro->axis = e->gyro->axis;
    }

    if (e->trigger){
        this->trigger = Trigger();
        this->trigger->name = e->trigger->name;
        if (e->trigger->deadzone) this->trigger->deadzone = e->trigger->deadzone;
    }

    if (e->dial){
        this->dial = Dial();
        this->dial->name = e->dial->name;
        if (e->dial->direction) this->dial->direction = e->dial->direction;
    }

    if (e->button) this->button = e->button;
}

void GamepadEvent::copy(EventBase& event){
    if (event.getEventType() != eEventType::eGamepad) return;
    GamepadEvent& e = static_cast<GamepadEvent&>(event);

    this->reset();

    if (e.axis){
        this->axis = Axis();
        this->axis->name = e.axis->name;
        if (e.axis->direction) this->axis->direction = e.axis->direction;
        if (e.axis->deadzone) this->axis->deadzone = e.axis->deadzone;
    }

    if (e.gyro){
        this->gyro = Gyro();
        this->gyro->name = e.gyro->name;
        if (e.gyro->direction) this->gyro->direction = e.gyro->direction;
        if (e.gyro->deadzone) this->gyro->deadzone = e.gyro->deadzone;
        if (e.gyro->axis) this->gyro->axis = e.gyro->axis;
    }

    if (e.trigger){
        this->trigger = Trigger();
        this->trigger->name = e.trigger->name;
        if (e.trigger->deadzone) this->trigger->deadzone = e.trigger->deadzone;
    }

    if (e.dial){
        this->dial = Dial();
        this->dial->name = e.dial->name;
        if (e.dial->direction) this->dial->direction = e.dial->direction;
    }

    if (e.button) this->button = e.button;
}

bool GamepadEvent::operator==(EventBase* event){
    if (event->getEventType() != eEventType::eGamepad) return false;
    GamepadEvent* e = static_cast<GamepadEvent*>(event);

    if (e == nullptr) return false;

    TopCheckP(axis){
        if (this->axis->name != e->axis->name) return false;
        EntryCheckP(axis, direction);
        EntryCheckP(axis, deadzone);
    }

    TopCheckP(gyro){
        if (this->gyro->name != e->gyro->name) return false;
        EntryCheckP(gyro, direction);
        EntryCheckP(gyro, deadzone);
        EntryCheckP(gyro, axis);
    }

    TopCheckP(trigger){
        if (this->trigger->name != e->trigger->name) return false;
        EntryCheckP(trigger, deadzone);
    }

    TopCheckP(dial){
        if (this->dial->name != e->dial->name) return false;
        EntryCheckP(dial, direction);
    }

    TopCheckP(button){
        if (this->button.value() != e->button.value()) return false;
    }

    return true;
}

bool GamepadEvent::operator==(EventBase& event){
    if (event.getEventType() != eEventType::eGamepad) return false;
    GamepadEvent& e = static_cast<GamepadEvent&>(event);

    TopCheckR(axis){
        if (this->axis->name != e.axis->name) return false;
        EntryCheckR(axis, direction);
        EntryCheckR(axis, deadzone);
    }

    TopCheckR(gyro){
        if (this->gyro->name != e.gyro->name) return false;
        EntryCheckR(gyro, direction);
        EntryCheckR(gyro, deadzone);
        EntryCheckR(gyro, axis);
    }

    TopCheckR(trigger){
        if (this->trigger->name != e.trigger->name) return false;
        EntryCheckR(trigger, deadzone);
    }

    TopCheckR(dial){
        if (this->dial->name != e.dial->name) return false;
        EntryCheckR(dial, direction);
    }

    TopCheckR(button)
        if (this->button.value() != e.button.value()) return false;

    return true;
}

#undef TopCheckR
#undef EntryCheckR

void GamepadEvent::reset(){
    this->axis = std::nullopt;
    this->gyro = std::nullopt;
    this->trigger = std::nullopt;
    this->dial = std::nullopt;
    this->button = std::nullopt;
}

bool GamepadEvent::isValid(){
    if (this->axis && !this->axis.value().isValid()) return false;
    if (this->gyro && !this->gyro.value().isValid()) return false;
    if (this->trigger && !this->trigger.value().isValid()) return false;
    if (this->dial && !this->dial.value().isValid()) return false;
    if (this->button && this->button.value() == PipeLayer::eGamepadButton::SIZE) return false;
    return !this->isEmpty();
}

bool GamepadEvent::isEmpty(){
    return (!axis.has_value() && !gyro.has_value() && !trigger.has_value() && !dial.has_value() && !button.has_value());
}