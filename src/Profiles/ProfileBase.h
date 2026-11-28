#ifndef PROFILEBASE_H
#define PROFILEBASE_H

#include "../YAMLSerializable.h"

class ProfileBase : public YAMLSerializable {
public:
    virtual uint getVersion() = 0;
    virtual bool isValid() = 0;
    virtual bool isEmpty() = 0;
};

#endif // PROFILEBASE_H
