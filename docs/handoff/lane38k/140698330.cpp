// iblis: std:c++17
#include <cstdint>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14052D920 { char a[4]; };
struct Component_1406966B0 { char a[4]; };
int sub_000000014052D920();   // 0x000000014052D920
int sub_00000001406966B0();   // 0x00000001406966B0
template<> inline entt::id_type entt::type_seq<Component_14052D920>::value() ENTT_NOEXCEPT { return sub_000000014052D920(); }
template<> inline entt::id_type entt::type_seq<Component_1406966B0>::value() ENTT_NOEXCEPT { return sub_00000001406966B0(); }

// Which of the 256 kinds, and its value.
struct Component_140527DF0
{
    unsigned char nKind;                       // 0x00
    int nValue;                                // 0x04
};
struct Component_14051EBB0
{
    Component_140527DF0 tKind;                 // 0x00
    char a08[0x288];
};
struct Component_140687D60
{
    unsigned int nName;                        // 0x00
};
struct Component_1406985D0
{
    unsigned int nName;                        // 0x00
};
template<> template<> entt::storage_traits<entt::entity, Component_140527DF0>::storage_type* entt::registry::assure<Component_140527DF0>();   // 0x0000000140527DF0
template<> template<> entt::storage_traits<entt::entity, Component_14051EBB0>::storage_type* entt::registry::assure<Component_14051EBB0>();   // 0x000000014051EBB0
template<> template<> entt::storage_traits<entt::entity, Component_140687D60>::storage_type* entt::registry::assure<Component_140687D60>();   // 0x0000000140687D60
Component_1406985D0* sub_00000001406985D0(entt::registry* pRegistry, const entt::entity nEntity);   // 0x00000001406985D0
// iblis: differs the published EnTT registry is used here, so the lookup takes that type

struct Filter_140698330
{
    const int* pValues;                        // 0x00
    const unsigned int* pName;                 // 0x08
    entt::entity nEntity;                      // 0x10
    bool bAll;                                 // 0x14

    bool Has(const Component_140527DF0& t) const { return pValues[t.nKind] == t.nValue; }
};

// True when the entity passes the filter: its kind has the value asked for, its name is the one asked for or empty, or it is
// the entity asked for.
// 0x0000000140698330
bool sub_0000000140698330(void* pUnused, entt::registry& tRegistry, const entt::entity nEntity, const Filter_140698330& tFilter)
{
    if (tRegistry.has<Component_14052D920>(nEntity))
        return true;
    if (!tFilter.bAll && tRegistry.has<Component_1406966B0>(nEntity))
        return false;
    if (const Component_140527DF0* const pKind = tRegistry.try_get<Component_140527DF0>(nEntity))
        return tFilter.pValues[pKind->nKind] == pKind->nValue;
    if (const Component_14051EBB0* const pOwner = tRegistry.try_get<Component_14051EBB0>(nEntity))
        return tFilter.Has(pOwner->tKind);
    if (const Component_140687D60* const pName = tRegistry.try_get<Component_140687D60>(nEntity))
    {
        if (pName->nName == 0)
            return true;
        return pName->nName == *tFilter.pName;
    }
    const Component_1406985D0* const pName = sub_00000001406985D0(&tRegistry, nEntity);
    if (!pName)
        return true;
    if (pName->nName == 0x811C9DC5 && tFilter.nEntity == entt::null)
        return true;
    return nEntity == tFilter.nEntity;
}
