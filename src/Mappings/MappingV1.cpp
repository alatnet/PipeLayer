#include "MappingV1.h"

#include "../Events/EventFactory.h"

MappingV1::~MappingV1(){
    this->clearTargets();
    delete source;
}

void MappingV1::deserialize(YAML::Node node){
    this->clearTargets();
    this->name = QString(node["name"].as<std::string>().c_str());

    if (source != nullptr){
        delete source;
        source = nullptr;
    }
    source = EventFactory::createEvent(
        EventBase::determineType(
            node["source_event"]
        )
    );
    if (source != nullptr) source->deserialize(node["source_event"]);

    if (node["target_events"].IsDefined() && node["target_events"].IsSequence()){
        for (int i=0;i<node["target_events"].size();i++){
            EventBase* event = EventFactory::createEvent(
                EventBase::determineType(
                    node["target_events"][i]
                )
            );

            if (event != nullptr){
                if (!this->targetsMap.contains(event->getEventType())) //create new event list in map
                    this->targetsMap.insert(event->getEventType(), QVector<EventBase*>());

                event->deserialize(node["target_events"][i]);
                //targets.push_back(event);

                this->targetsMap[event->getEventType()].push_back(event);
            }
        }
    }
}

YAML::Node MappingV1::serialize(){
    YAML::Node ret;

    ret["name"] = name.toStdString();
    ret["source_event"] = source->serialize();

    for (QVector<EventBase*> targetVector : this->targetsMap.values()){ //for each event type
        for (EventBase* target : targetVector){ //for each event in the list
            if (target->isValid()) //check if the data is valid
                ret["target_events"].push_back(target->serialize());
        }
    }

    return ret;
}

void MappingV1::clearTargets(){
    if (this->targetsMap.isEmpty()) return;
    for (QVector<EventBase*> targetVector : this->targetsMap.values()){
        for (EventBase* target : targetVector){
            delete target;
        }
        targetVector.clear();
    }
    this->targetsMap.clear();
}

bool MappingV1::isValid(){
    //TODO
    if (source == nullptr) return false;
    if (!source->isValid()) return false;

    for (QVector<EventBase*> targetVector : this->targetsMap.values()) //for each event type
        for (EventBase* target : targetVector) //for each event in the list
            if (!target->isValid()) return false;

    //return !this->isEmpty();
    return true;
}

bool MappingV1::isEmpty(){
    return (source != nullptr) && (!source->isEmpty()) && !targetsMap.isEmpty();
}