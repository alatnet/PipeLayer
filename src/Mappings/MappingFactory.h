#ifndef MAPPINGFACTORY_H
#define MAPPINGFACTORY_H

#include "MappingBase.h"

class MappingFactory
{
public:
    static MappingBase* createMapping(uint version);
};

#endif // MAPPINGFACTORY_H
