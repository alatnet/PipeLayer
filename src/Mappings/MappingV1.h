#ifndef MAPPINGV1_H
#define MAPPINGV1_H

#include <QString>
#include <QVector>
#include <QMap>

#include "MappingBase.h"
#include "../Events/EventBase.h"

class MappingV1 : public MappingBase {
public:
    ~MappingV1();

public:
    QString name;
    EventBase* source = nullptr;
    QMap<EventBase::eEventType,QVector<EventBase*>> targetsMap;

public:
    uint getVersion() { return 1; }
    bool isValid();
    bool isEmpty();

public:
    void deserialize(YAML::Node node);
    YAML::Node serialize();

private:
    void clearTargets();
};

#endif // MAPPINGV1_H
