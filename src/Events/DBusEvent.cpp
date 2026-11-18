#include "DBusEvent.h"

void DBusEvent::deserialize(YAML::Node node){
    this->dbus = QString(node["dbus"].as<std::string>().c_str());
}

YAML::Node DBusEvent::serialize(){
    YAML::Node ret;

    ret["dbus"] = this->dbus.toStdString();

    return ret;
}

void DBusEvent::copy(EventBase* event){
    if (event->getEventType() != eEventType::eDBus) return;
    DBusEvent* e = static_cast<DBusEvent*>(event);

    this->dbus = e->dbus;
}

void DBusEvent::copy(EventBase& event){
    if (event.getEventType() != eEventType::eDBus) return;
    DBusEvent e = static_cast<DBusEvent&>(event);

    this->dbus = e.dbus;
}

bool DBusEvent::operator==(EventBase* event){
    if (event->getEventType() != eEventType::eDBus) return false;
    DBusEvent* e = static_cast<DBusEvent*>(event);

    return e->dbus == this->dbus;
}

bool DBusEvent::operator==(EventBase& event){
    if (event.getEventType() != eEventType::eDBus) return false;
    DBusEvent e = static_cast<DBusEvent&>(event);

    return e.dbus == this->dbus;
}