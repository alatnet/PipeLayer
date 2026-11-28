#ifndef PROFILEV1_H
#define PROFILEV1_H

#include <optional>

#include <QString>
#include <QVector>
//#include <QMap>

#include "ProfileBase.h"
#include "../Mappings/MappingBase.h"

class ProfileV1 : public ProfileBase {
public:
    ~ProfileV1();

public:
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

public:
    QString name = "";
    std::optional<QString> description;
    std::optional<uTargetDevices> targetDevices;

    QVector<MappingBase*> mappings;
    //QMap<QString, MappingBase*> layers;

public:
    uint getVersion(){ return 1; }
    bool isValid();
    bool isEmpty();

public:
    void deserialize(YAML::Node node);
    YAML::Node serialize();

private:
    void clearMappings();
};

#endif // PROFILEV1_H
