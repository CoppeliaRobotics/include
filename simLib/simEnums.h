#pragma once

#include <simLib/simConst.h>

#if defined(__cplusplus) && defined(COPPELIASIM)

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// String conversion helpers for the enums declared in simConst.h.
// The data is generated directly from the X-macro lists in simConst.h, so it
// stays in sync with the enum definitions without needing a reflection library.
namespace simEnums
{

struct Entry
{
    int value;
    const char* name;
};

template<typename E>
struct Info;

#define X(enum_name, item_name, val, item_name_mixed_case) { static_cast<int>(sim_##enum_name##_##item_name), #item_name_mixed_case },
#define SIM_ENUM_INFO(E, M) \
    template<> \
    struct Info<E> \
    { \
        static const std::vector<Entry>& entries() \
        { \
            static const std::vector<Entry> entries_ = { M }; \
            return entries_; \
        } \
    };
SIM_ENUM_INFO(proximitySensorType, PROXIMITYSENSORTYPE)
SIM_ENUM_INFO(simulationState, SIMULATIONSTATE)
SIM_ENUM_INFO(sceneObjectType, SCENEOBJECTTYPE_ITEMS)
SIM_ENUM_INFO(lightType, LIGHTTYPE)
SIM_ENUM_INFO(jointType, JOINTTYPE)
SIM_ENUM_INFO(shapeType, SHAPETYPE)
SIM_ENUM_INFO(parentingMode, PARENTINGMODE)
SIM_ENUM_INFO(scriptType, SCRIPTTYPE)
SIM_ENUM_INFO(scriptState, SCRIPTSTATE)
SIM_ENUM_INFO(codeLang, CODELANG)
SIM_ENUM_INFO(scriptExecOrder, SCRIPTEXECORDER)
SIM_ENUM_INFO(markerType, MARKEROBJECTTYPE)
SIM_ENUM_INFO(markerOptions, MARKEROPTIONS)
SIM_ENUM_INFO(jointMode, JOINTMODE)
SIM_ENUM_INFO(jointDynamicsCtrlMode, JOINTDYNCTRLMODE)
SIM_ENUM_INFO(verbosity, VERBOSITY)
SIM_ENUM_INFO(physicsEngine, PHYSICSENGINE)
SIM_ENUM_INFO(dummyType, DUMMYTYPE)
SIM_ENUM_INFO(materialComponent, MATERIALCOMPONENT)
SIM_ENUM_INFO(stringType, STRINGTYPE)
SIM_ENUM_INFO(propertyReturns, PROPERTYRETURNS)
SIM_ENUM_INFO(platform, PLATFORM)
SIM_ENUM_INFO(appFlavor, APPFLAVOR)
SIM_ENUM_INFO(headlessMode, HEADLESSMODE)
SIM_ENUM_INFO(textureApplyMode, TEXTUREAPPLYMODE)
SIM_ENUM_INFO(primitiveType, PRIMITIVETYPE)
SIM_ENUM_INFO(forceSensorFilter, FORCESENSORFILTER)
SIM_ENUM_INFO(renderMode, RENDERMODE)
SIM_ENUM_INFO(handle, HANDLEENUMS)
SIM_ENUM_INFO(ruckig, RUCKIGENUMS)
SIM_ENUM_INFO(bulletConstrSolverType, BULLETCONSTRSOLVERTYPEENUMS)
SIM_ENUM_INFO(vortexBodyFrictionModel, VORTEXBODYFRICTIONMODELENUMS)
SIM_ENUM_INFO(propertyInfoFlags, PROPERTYINFOFLAGSENUMS)
SIM_ENUM_INFO(propertyType, PROPERTYTYPESENUMS)
#undef SIM_ENUM_INFO
#undef X

template<typename E>
const std::vector<Entry>& entries()
{
    return Info<E>::entries();
}

// Enums may declare several enumerators with the same value. Only the first
// declared name of each distinct value is used.
template<typename E>
const std::vector<Entry>& uniqueEntries()
{
    static const std::vector<Entry> uniqueEntries_ = []() {
        std::vector<Entry> result;
        for (const Entry& e : entries<E>())
        {
            bool found = false;
            for (const Entry& u : result)
            {
                if (u.value == e.value)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                result.push_back(e);
        }
        return result;
    }();
    return uniqueEntries_;
}

// Some C++ enum class enumerators use an alternative spelling because the
// original C name is a C++ keyword. Expose the keyword spelling through the
// string-based API.
inline const char* publicName(const char* enumName)
{
    struct Replacement
    {
        const char* from;
        const char* to;
    };
    static constexpr Replacement replacements[] = {
        {"bool_", "bool"},
        {"int_", "int"},
        {"float_", "float"},
        {"long_", "long"},
        {"enum_", "enum"},
        {"default_", "default"},
    };
    for (const Replacement& replacement : replacements)
    {
        if (std::string_view(enumName) == replacement.from)
            return replacement.to;
    }
    return enumName;
}

template<typename E>
std::optional<E> cast(int value)
{
    for (const Entry& e : uniqueEntries<E>())
    {
        if (e.value == value)
            return static_cast<E>(value);
    }
    return std::nullopt;
}

template<typename E>
std::optional<E> cast(std::string_view name)
{
    for (const Entry& e : uniqueEntries<E>())
    {
        if (name == publicName(e.name))
            return static_cast<E>(e.value);
    }
    return std::nullopt;
}

template<typename E>
std::string_view name(E value)
{
    const int intValue = static_cast<int>(value);
    for (const Entry& e : uniqueEntries<E>())
    {
        if (e.value == intValue)
            return publicName(e.name);
    }
    return std::string_view("");
}

using NameValuePair = std::pair<std::string, int>;

template<typename E>
std::vector<NameValuePair> namesAndValues()
{
    std::vector<NameValuePair> nameValues;
    for (const Entry& e : uniqueEntries<E>())
    {
        nameValues.emplace_back(publicName(e.name), e.value);
    }
    return nameValues;
}

template<typename E>
std::map<int, std::string> toStringMap()
{
    std::map<int, std::string> enumToString;
    for (const Entry& e : uniqueEntries<E>())
        enumToString.emplace(e.value, publicName(e.name));
    return enumToString;
}

} // namespace simEnums

#endif // defined(__cplusplus) && defined(COPPELIASIM)
