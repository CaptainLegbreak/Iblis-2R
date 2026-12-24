// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1405F5450 { int nValue = -1; };

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

struct Value_14059CBC0;
struct Vector_14059CBC0
{
    Value_14059CBC0& sub_000000014059CBC0(const Value_14059CBC0& tValue);   // 0x000000014059CBC0
};

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new and removed ones.
struct Storage_1405F5450 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405F5450> tInstances;                           // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50
    entt::sigh<void(entt::registry&, const entt::entity)> tDestruction;    // 0x68

    Component_1405F5450& Get(const entt::entity nEntity) { return tInstances[index(nEntity)]; }
    Component_1405F5450* TryGet(const entt::entity nEntity) { return contains(nEntity) ? &Get(nEntity) : nullptr; }
    Component_1405F5450& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        const Component_1405F5450 tNew{};
        reinterpret_cast<Vector_14059CBC0*>(&tInstances)->sub_000000014059CBC0(reinterpret_cast<const Value_14059CBC0&>(tNew));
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

struct Registry_1405A56A0
{
    Storage_1405F5450& Assure();   // 0x00000001405A56A0
};
void* sub_00000001406DB100();   // 0x00000001406DB100

struct EntityList_1405F5360
{
    char a00[0x10];
    entt::entity* pEntities;                   // 0x10
    unsigned long long nCount;              // 0x18
};
struct Group_1405F5360
{
    EntityList_1405F5360* pList;                   // 0x000
    char a08[0x1E0];
};
extern Group_1405F5360 g_0000000141E1EA88[];   // 0x0000000141E1EA88

// Gives every entity of a slot's group the value, or takes the component off them when it is negative.
// 0x00000001405F5450
void sub_00000001405F5450(int nSlot, int nValue)
{
    if ((unsigned int)nSlot > 64)
        return;
    Group_1405F5360* pSlot = &g_0000000141E1EA88[nSlot];
    if (!pSlot->pList)
        return;
    void* pRegistry = sub_00000001406DB100();
    EntityList_1405F5360* pList = pSlot->pList;
    entt::entity* pLast = pList->pEntities + pList->nCount;
    for (entt::entity* p = pList->pEntities; p != pLast; ++p)
    {
        const entt::entity nEntity = *p;
        if (nValue >= 0)
        {
            Storage_1405F5450& tStorage = ((Registry_1405A56A0*)pRegistry)->Assure();
            Component_1405F5450& t = tStorage.contains(nEntity) ? tStorage.Get(nEntity) : tStorage.Emplace(*(entt::registry*)pRegistry, nEntity);
            t.nValue = nValue;
        }
        else if (((Registry_1405A56A0*)pRegistry)->Assure().TryGet(nEntity))
        {
            ((Registry_1405A56A0*)pRegistry)->Assure().Remove(*(entt::registry*)pRegistry, nEntity);
        }
    }
}
