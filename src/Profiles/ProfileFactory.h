#ifndef PROFILEFACTORY_H
#define PROFILEFACTORY_H

#include "ProfileBase.h"

class ProfileFactory
{
public:
    static ProfileBase* createProfile(uint version);
};

#endif // PROFILEFACTORY_H
