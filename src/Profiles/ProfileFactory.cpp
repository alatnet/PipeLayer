#include "ProfileFactory.h"

#include "ProfileV1.h"

ProfileBase* ProfileFactory::createProfile(uint version){
    switch(version){
    case 1:
        return new ProfileV1();
    }

    return nullptr;
}