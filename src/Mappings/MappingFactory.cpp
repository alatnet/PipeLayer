#include "MappingFactory.h"

#include "MappingV1.h"

MappingBase* MappingFactory::createMapping(uint version){
    switch (version){
    case 1:
        return new MappingV1();
    }

    return nullptr;
}