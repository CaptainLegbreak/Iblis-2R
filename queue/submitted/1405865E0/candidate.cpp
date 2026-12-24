// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1405865E0 { int nValue = -1; };

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

struct Value_14052E290;
struct Vector_14052E290
{
    Value_14052E290& sub_000000014052E290(const Value_14052E290& tValue);   // 0x000000014052E290
};

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new and removed ones.
struct Storage_1405865E0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405865E0> tInstances;                           // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50
    entt::sigh<void(entt::registry&, const entt::entity)> tDestruction;    // 0x68

    Component_1405865E0& Get(const entt::entity nEntity) { return tInstances[index(nEntity)]; }
    Component_1405865E0* TryGet(const entt::entity nEntity) { return contains(nEntity) ? &Get(nEntity) : nullptr; }
    Component_1405865E0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        const Component_1405865E0 tNew{};
        reinterpret_cast<Vector_14052E290*>(&tInstances)->sub_000000014052E290(reinterpret_cast<const Value_14052E290&>(tNew));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return Get(nEntity);
    }
    void Remove(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tDestruction.publish(tRegistry, nEntity);
        remove(nEntity);
    }
};

struct Registry_140536D70
{
    Storage_1405865E0& Assure();   // 0x0000000140536D70
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct EntityList_1405864F0
{
    char a00[0x10];
    entt::entity* pEntities;                   // 0x10
    unsigned long long nCount;              // 0x18
};
struct Group_1405864F0
{
    EntityList_1405864F0* pList;                   // 0x000
    char a08[0x1E0];
};
extern Group_1405864F0 g_0000000141D2F808[];   // 0x0000000141D2F808

// Gives every entity of a slot's group the value, or takes the component off them when it is negative.
// 0x00000001405865E0
void sub_00000001405865E0(int nSlot, int nValue)
{
    if ((unsigned int)nSlot > 64)
        return;
    Group_1405864F0* pSlot = &g_0000000141D2F808[nSlot];
    if (!pSlot->pList)
        return;
    void* pRegistry = sub_000000014066B4D0();
    EntityList_1405864F0* pList = pSlot->pList;
    entt::entity* pLast = pList->pEntities + pList->nCount;
    for (entt::entity* p = pList->pEntities; p != pLast; ++p)
    {
        const entt::entity nEntity = *p;
        if (nValue >= 0)
        {
            Storage_1405865E0& tStorage = ((Registry_140536D70*)pRegistry)->Assure();
            Component_1405865E0& t = tStorage.contains(nEntity) ? tStorage.Get(nEntity) : tStorage.Emplace(*(entt::registry*)pRegistry, nEntity);
            t.nValue = nValue;
        }
        else if (((Registry_140536D70*)pRegistry)->Assure().TryGet(nEntity))
        {
            ((Registry_140536D70*)pRegistry)->Assure().Remove(*(entt::registry*)pRegistry, nEntity);
        }
    }
}
