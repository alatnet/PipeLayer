#ifndef ENUMUTILS_H
#define ENUMUTILS_H

#define ENUM_REQ(yamlName, variable, enumName) \
{ \
        std::string val = node[#yamlName].as<std::string>(); \
        auto eVal = magic_enum::enum_cast<enumName>(val); \
        if (eVal.has_value()) variable = eVal.value(); \
        else variable = enumName::SIZE; \
}

#define ENUM_OPT(yamlName, variable, enumName) \
if (node[#yamlName].IsDefined()){ \
        std::string val = node[#yamlName].as<std::string>(); \
        auto eVal = magic_enum::enum_cast<enumName>(val); \
        if (eVal.has_value()) variable = eVal.value(); \
}

#endif // ENUMUTILS_H
