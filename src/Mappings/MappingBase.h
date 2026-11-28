#ifndef MAPPINGBASE_H
#define MAPPINGBASE_H

#include "../YAMLSerializable.h"

class MappingBase : public YAMLSerializable {
public:
    virtual uint getVersion() = 0;
    virtual bool isValid() = 0;
    virtual bool isEmpty() = 0;
};

#endif // MAPPINGBASE_H
