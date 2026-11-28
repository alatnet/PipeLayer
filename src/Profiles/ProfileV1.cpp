#include "ProfileV1.h"

#include <stdexcept>

#include "../Mappings/MappingFactory.h"

#include "../Enums.h"

ProfileV1::~ProfileV1(){
    this->clearMappings();
}

void ProfileV1::deserialize(YAML::Node node){
    //check kind and version
    uint version = node["version"].as<uint>();
    QString kind = QString(node["kind"].as<std::string>().c_str());

    //throw error for incorrect profile version or yaml kind
    if (version != 1 || kind != "DeviceProfile")
        throw new std::runtime_error("Wrong Profile Version or Kind.");

    //reset profile
    this->clearMappings();
    this->description = std::nullopt;
    this->targetDevices = std::nullopt;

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
            MappingBase *m = MappingFactory::createMapping(1);
            m->deserialize(node["mapping"][i]);
            this->mappings.push_back(m);
        }
    }
}

YAML::Node ProfileV1::serialize(){
    YAML::Node ret;

    ret["version"] = 1;
    ret["kind"] = "DeviceProfile";
    ret["name"] = name.toStdString();
    if (description) ret["description"] = description.value().toStdString();

    if (targetDevices) {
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

    for (MappingBase* map : mappings){
        if (map->isValid()){
            ret["mapping"].push_back(map->serialize());
        }
    }

    return ret;
}

void ProfileV1::clearMappings(){
    if (this->mappings.isEmpty()) return;
    for(MappingBase* m : this->mappings) delete m;
    mappings.clear();
}

bool ProfileV1::isValid(){
    for(MappingBase* m : this->mappings)
        if (!m->isValid()) return false;
    //return !this->isEmpty();
    return true;
}

bool ProfileV1::isEmpty(){
    return mappings.isEmpty();
}