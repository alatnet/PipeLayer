#include "KeyboardEvent.h"

#include "../EnumUtils.h"

void KeyboardEvent::deserialize(YAML::Node node){
    std::string val = node["keyboard"].as<std::string>();
    auto eVal = magic_enum::enum_cast<PipeLayer::eKeyboard>(val.c_str());

    if (eVal.has_value()){
        this->key = eVal.value();
    } else {
        this->key = PipeLayer::eKeyboard::SIZE;
    }

    ENUM_REQ(keyboard, key, PipeLayer::eKeyboard);
}

YAML::Node KeyboardEvent::serialize(){
    YAML::Node ret;

    ret["keyboard"] = magic_enum::enum_name(this->key);

    return ret;
}

void KeyboardEvent::copy(EventBase* event){
    if (event->getEventType() != eEventType::eKeyboard) return;
    KeyboardEvent* e = static_cast<KeyboardEvent*>(event);

    this->key = e->key;
}

void KeyboardEvent::copy(EventBase& event){
    if (event.getEventType() != eEventType::eKeyboard) return;
    KeyboardEvent e = static_cast<KeyboardEvent&>(event);

    this->key = e.key;
}

bool KeyboardEvent::operator==(EventBase* event){
    if (event->getEventType() != eEventType::eKeyboard) return false;
    KeyboardEvent* e = static_cast<KeyboardEvent*>(event);

    return this->key == e->key;
}

bool KeyboardEvent::operator==(EventBase& event){
    if (event.getEventType() != eEventType::eKeyboard) return false;
    KeyboardEvent e = static_cast<KeyboardEvent&>(event);

    return this->key == e.key;
}