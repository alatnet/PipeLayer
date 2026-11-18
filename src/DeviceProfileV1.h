#ifndef DEVICEPROFILEV1_H
#define DEVICEPROFILEV1_H

#include <QString>
#include <QVariant>
#include <QVector>

#include <optional>

#include <yaml-cpp/yaml.h>

namespace PipeLayer {
    namespace Device {
        namespace Event {
            struct TouchMotion{
                std::optional<QString> region;
                std::optional<uint> speed_pps;

                void deserialize(YAML::Node node){
                    if (node["region"].IsDefined()) region = QString(node["region"].as<std::string>().c_str());
                    if (node["speed_pps"].IsDefined()) speed_pps = node["region"].as<uint>();
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    if (region) ret["region"] = region.value().toStdString();
                    if (speed_pps) ret["speed_pps"] = speed_pps.value();
                    return ret;
                }
            };

            struct Touch {
                std::optional<TouchMotion> motion;
                std::optional<QString> button;

                void deserialize(YAML::Node node){
                    if (node["motion"].IsDefined()){
                        motion = TouchMotion();
                        motion.value().deserialize(node["motion"]);
                    }
                    if (node["button"].IsDefined()) button = QString(node["button"].as<std::string>().c_str());
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    if (motion) ret["motion"] = motion.value().serialize();
                    if (button) ret["button"] = button.value().toStdString();
                    return ret;
                }
            };

            struct Touchpad {
                std::optional<QString> name;
                std::optional<Touch> touch;

                void deserialize(YAML::Node node){
                    if (node["name"].IsDefined()) name = QString(node["name"].as<std::string>().c_str());
                    if (node["touch"].IsDefined()){
                        touch = Touch();
                        touch.value().deserialize(node["touch"]);
                    }
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    if (name) ret["name"] = name.value().toStdString();
                    if (touch) ret["touch"] = touch.value().serialize();
                    return ret;
                }
            };

            struct MouseMotion {
                std::optional<QString> direction;
                std::optional<uint> speed_pps;

                void deserialize(YAML::Node node){
                    if (node["direction"].IsDefined()) direction = QString(node["direction"].as<std::string>().c_str());
                    if (node["speed_pps"].IsDefined()) speed_pps = node["speed_pps"].as<uint>();
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    if (direction) ret["direction"] = direction.value().toStdString();
                    if (speed_pps) ret["speed_pps"] = speed_pps.value();
                    return ret;
                }
            };

            struct Mouse {
                std::optional<MouseMotion> motion;
                std::optional<QString> button;

                void deserialize(YAML::Node node){
                    if (node["motion"].IsDefined()){
                        motion = MouseMotion();
                        motion.value().deserialize(node["motion"]);
                    }

                    if (node["button"].IsDefined()) button = QString(node["button"].as<std::string>().c_str());
                }

                YAML::Node serialize(){
                    YAML::Node ret;

                    if (motion) ret["motion"] = motion.value().serialize();
                    if (button) ret["button"] = button.value().toStdString();

                    return ret;
                }
            };

            struct Axis {
                QString name;
                std::optional<QString> direction;
                std::optional<float> deadzone;

                void deserialize(YAML::Node node){
                    name = QString(node["name"].as<std::string>().c_str());
                    if (node["direction"].IsDefined()) direction = QString(node["direction"].as<std::string>().c_str());
                    if (node["deadzone"].IsDefined()) deadzone = node["deadzone"].as<float>();
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    ret["name"] = name.toStdString();
                    if (direction) ret["direction"] = direction.value().toStdString();
                    if (deadzone) ret["deadzone"] = deadzone.value();
                    return ret;
                }
            };

            struct Trigger {
                QString name;
                std::optional<float> deadzone;

                void deserialize(YAML::Node node){
                    name = QString(node["name"].as<std::string>().c_str());
                    if (node["deadzone"].IsDefined()) deadzone = node["deadzone"].as<float>();
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    ret["name"] = name.toStdString();
                    if (deadzone) ret["deadzone"] = deadzone.value();
                    return ret;
                }
            };

            struct Dial {
                QString name;
                std::optional<QString> direction;

                void deserialize(YAML::Node node){
                    name = QString(node["name"].as<std::string>().c_str());
                    if (node["direction"].IsDefined()) direction = QString(node["direction"].as<std::string>().c_str());
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    ret["name"] = name.toStdString();
                    if (direction) ret["direction"] = direction.value().toStdString();
                    return ret;
                }
            };

            struct Gyro {
                QString name;
                std::optional<QString> direction;
                std::optional<float> deadzone;
                std::optional<QString> axis;

                void deserialize(YAML::Node node){
                    name = QString(node["name"].as<std::string>().c_str());
                    if (node["direction"].IsDefined()) direction = QString(node["direction"].as<std::string>().c_str());
                    if (node["deadzone"].IsDefined()) deadzone = node["deadzone"].as<float>();
                    if (node["axis"].IsDefined()) axis = QString(node["axis"].as<std::string>().c_str());
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    ret["name"] = name.toStdString();
                    if (direction) ret["direction"] = direction.value().toStdString();
                    if (deadzone) ret["deadzone"] = deadzone.value();
                    if (axis) ret["axis"] = axis.value().toStdString();
                    return ret;
                }
            };

            struct Gamepad {
                std::optional<Axis> axis;
                std::optional<Gyro> gyro;
                std::optional<Trigger> trigger;
                std::optional<Dial> dial;
                std::optional<QString> button;

                void deserialize(YAML::Node node){
                    if (node["axis"].IsDefined()){
                        axis = Axis();
                        axis.value().deserialize(node["axis"]);
                    }

                    if (node["gyro"].IsDefined()){
                        gyro = Gyro();
                        gyro.value().deserialize(node["gyro"]);
                    }

                    if (node["trigger"].IsDefined()){
                        trigger = Trigger();
                        trigger.value().deserialize(node["trigger"]);
                    }

                    if (node["dial"].IsDefined()){
                        dial = Dial();
                        dial.value().deserialize(node["dial"]);
                    }

                    if (node["button"].IsDefined()) button = QString(node["button"].as<std::string>().c_str());
                }

                YAML::Node serialize(){
                    YAML::Node ret;
                    if (axis) ret["axis"] = axis.value().serialize();
                    if (gyro) ret["gyro"] = gyro.value().serialize();
                    if (trigger) ret["trigger"] = trigger.value().serialize();
                    if (dial) ret["dial"] = dial.value().serialize();
                    if (button) ret["button"] = button.value().toStdString();
                    return ret;
                }
            };

            struct V1 {
                std::optional<QString> keyboard;
                std::optional<Mouse> mouse;
                std::optional<Touchpad> touchpad;
                std::optional<Touch> touchscreen;
                std::optional<QString> dbus;
                std::optional<Gamepad> gamepad;

                void deserialize(YAML::Node node) {
                    if (node["keyboard"].IsDefined()) { this->keyboard = QString(node["keyboard"].as<std::string>().c_str()); }
                    if (node["mouse"].IsDefined()) {
                        mouse = Mouse();
                        mouse.value().deserialize(node["mouse"]);
                    }
                    if (node["touchpad"].IsDefined()) {
                        touchpad = Touchpad();
                        touchpad.value().deserialize(node["touchpad"]);
                    }
                    if (node["touchscreen"].IsDefined()) {
                        touchscreen = Touch();
                        touchscreen.value().deserialize(node["touchscreen"]);
                    }
                    if (node["dbus"].IsDefined()) { this->dbus = QString(node["dbus"].as<std::string>().c_str()); }
                    if (node["gamepad"].IsDefined()) {
                        gamepad = Gamepad();
                        gamepad.value().deserialize(node["gamepad"]);
                    }
                }

                YAML::Node serialize() {
                    YAML::Node ret;

                    if (keyboard) ret["keyboard"] = keyboard.value().toStdString();
                    if (mouse) ret["mouse"] = mouse.value().serialize();
                    if (touchpad) ret["touchpad"] = mouse.value().serialize();
                    if (touchscreen) ret["touchscreen"] = touchscreen.value().serialize();
                    if (dbus) ret["dbus"] = dbus.value().toStdString();
                    if (gamepad) ret["gamepad"] = gamepad.value().serialize();

                    return ret;
                }
            };
        }

        namespace Mapping {
            struct V1{
                QString name;
                Event::V1 source;
                QVector<Event::V1*> targets;

                ~V1(){
                    for(Event::V1* t : targets) delete t;
                    targets.clear();
                }

                void deserialize(YAML::Node node){
                    this->name = QString(node["name"].as<std::string>().c_str());
                    source.deserialize(node["source_event"]);

                    if (node["target_events"].IsDefined() && node["target_events"].IsSequence()){
                        for (int i=0;i<node["target_events"].size();i++){
                            Event::V1 *e = new Event::V1();
                            e->deserialize(node["target_events"][i]);
                            targets.push_back(e);
                        }
                    }
                }

                YAML::Node serialize(){
                    YAML::Node ret;

                    ret["name"] = name.toStdString();
                    ret["source_event"] = source.serialize();

                    for(Event::V1 *target : targets){
                        ret["target_events"].push_back(target->serialize());
                    }

                    return ret;
                }
            };
        }

        namespace Profile {
            /*enum class eTargetDevices {
                deck = 1 << 0,
                deck_uhid = 1 << 1,
                ds5 = 1 << 2,
                ds5_edge = 1 << 3,
                gamepad = 1 << 4,
                hori_steam = 1 << 5,
                keyboard = 1 << 6,
                mouse = 1 << 7,
                touchpad = 1 << 8,
                touchscreen = 1 << 9,
                xb360 = 1 << 10,
                xbox_elite = 1 << 11,
                xbox_series = 1 << 12
            };*/

            union uTargetDevices {
                uint16_t data = 0x00;
                struct {
                    bool deck : 1;
                    bool deck_uhid : 1;
                    bool ds5 : 1;
                    bool ds5_edge : 1;
                    bool gamepad : 1;
                    bool hori_steam : 1;
                    bool keyboard : 1;
                    bool mouse : 1;
                    bool touchpad : 1;
                    bool touchscreen : 1;
                    bool xb360 : 1;
                    bool xbox_elite : 1;
                    bool xbox_series : 1;
                    int unused : 3;
                };
            };

            struct V1 {
                uint version = 1;
                QString kind = "DeviceProfile";
                QString name = "";
                std::optional<QString> description;
                std::optional<uTargetDevices> targetDevices;

                QVector<Mapping::V1*> mapping;

                ~V1() {
                    for(Mapping::V1* m : mapping) delete m;
                    mapping.clear();
                }

                void deserialize(YAML::Node node){
                    version = node["version"].as<uint>();
                    kind = QString(node["kind"].as<std::string>().c_str());
                    name = QString(node["name"].as<std::string>().c_str());

                    if (node["description"].IsDefined())
                        description = QString(node["description"].as<std::string>().c_str());

                    if (node["target_devices"].IsDefined() && node["target_devices"].IsSequence()){
                        targetDevices = uTargetDevices();

                        for (int i=0;i<node["target_devices"].size();i++){
                            std::string device = node["target_devices"][i].as<std::string>();

                            if (device == "deck") targetDevices.value().deck = true;
                            else if (device == "deck-uhid") targetDevices.value().deck_uhid = true;
                            else if (device == "ds5") targetDevices.value().ds5 = true;
                            else if (device == "ds5-edge") targetDevices.value().ds5_edge = true;
                            else if (device == "gamepad") targetDevices.value().gamepad = true;
                            else if (device == "hori-steam") targetDevices.value().hori_steam = true;
                            else if (device == "keyboard") targetDevices.value().keyboard = true;
                            else if (device == "mouse") targetDevices.value().mouse = true;
                            else if (device == "touchpad") targetDevices.value().touchpad = true;
                            else if (device == "touchscreen") targetDevices.value().touchscreen = true;
                            else if (device == "xb360") targetDevices.value().xb360 = true;
                            else if (device == "xbox-elite") targetDevices.value().xbox_elite = true;
                            else if (device == "xbox-series") targetDevices.value().xbox_series = true;
                        }
                    }

                    if (node["mapping"].IsDefined() && node["mapping"].IsSequence()){
                        for (int i=0; i<node["mapping"].size(); i++){
                            Mapping::V1 *m = new Mapping::V1();
                            m->deserialize(node["mapping"][i]);
                            this->mapping.push_back(m);
                        }
                    }
                }

                YAML::Node serialize(){
                    YAML::Node ret;

                    ret["version"] = version;
                    ret["kind"] = kind.toStdString();
                    ret["name"] = name.toStdString();
                    if (description) ret["description"] = description.value().toStdString();

                    if (targetDevices){
                        if (targetDevices.value().deck) ret["target_devices"].push_back("deck");
                        if (targetDevices.value().deck_uhid) ret["target_devices"].push_back("deck-uhid");
                        if (targetDevices.value().ds5) ret["target_devices"].push_back("ds5");
                        if (targetDevices.value().ds5_edge) ret["target_devices"].push_back("ds5-edge");
                        if (targetDevices.value().gamepad) ret["target_devices"].push_back("gamepad");
                        if (targetDevices.value().hori_steam) ret["target_devices"].push_back("hori-steam");
                        if (targetDevices.value().keyboard) ret["target_devices"].push_back("keyboard");
                        if (targetDevices.value().mouse) ret["target_devices"].push_back("mouse");
                        if (targetDevices.value().touchpad) ret["target_devices"].push_back("touchpad");
                        if (targetDevices.value().touchscreen) ret["target_devices"].push_back("touchscreen");
                        if (targetDevices.value().xb360) ret["target_devices"].push_back("xb360");
                        if (targetDevices.value().xbox_elite) ret["target_devices"].push_back("xbox-elite");
                        if (targetDevices.value().xbox_series) ret["target_devices"].push_back("xbox-series");
                    }

                    for (Mapping::V1 *map : mapping){
                        ret["mapping"].push_back(map->serialize());
                    }

                    return ret;
                }
            };
        }
    }
}

#endif // DEVICEPROFILEV1_H
