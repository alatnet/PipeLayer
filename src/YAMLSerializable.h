#ifndef YAMLSERIALIZABLE_H
#define YAMLSERIALIZABLE_H

#include "yaml-cpp/yaml.h"

class YAMLSerializable {
public:
    virtual void deserialize(YAML::Node node) = 0;
    virtual YAML::Node serialize() = 0;
};

#endif // YAMLSERIALIZABLE_H
