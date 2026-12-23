// EnTT 3.6 (MIT): adds a copy of a component to an entity and tells the listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Eight bytes with a copy of their own; what they hold isn't known.
struct Value_14070E840
{
    unsigned long long nValue;       // 0x00

    Value_14070E840() = default;
    Value_14070E840(const Value_14070E840& tOther) : nValue(tOther.nValue) {}
};
struct Entry_14070E840
{
    float fField00;                  // 0x00
    Value_14070E840 tField08;        // 0x08
    Value_14070E840 tField10;        // 0x10

    Entry_14070E840() : fField00(0.0f), tField08{}, tField10{} {}
    Entry_14070E840(const Entry_14070E840& tOther) : fField00(tOther.fField00), tField08(tOther.tField08), tField10(tOther.tField10) {}
};
struct Component_14070E840
{
    Entry_14070E840 tFirst;          // 0x00
    Entry_14070E840 tSecond;         // 0x18
    Entry_14070E840 tThird;          // 0x30
    Entry_14070E840 tFourth;         // 0x48
};

template<> template<> __declspec(noalias) Component_14070E840* std::vector<Component_14070E840>::_Emplace_reallocate<Component_14070E840>(Component_14070E840* const pWhere, Component_14070E840&& tValue);   // 0x00000001406FE770
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out (sigh_storage_mixin over basic_storage).
struct Storage_1406FBD00 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14070E840> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_14070E840& Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14070E840& tValue);
};

// 0x00000001406FBD00
Component_14070E840& Storage_1406FBD00::Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14070E840& tValue)
{
    tInstances.push_back(Component_14070E840{tValue});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
