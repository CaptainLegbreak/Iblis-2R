// iblis: std:c++17
// One step of the room's upkeep: visits the entities with all three components, then lets go of the oldest queued ones.
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }
struct First_140528000
{
    int a00[1];
};
struct Second_140528000
{
    int a00[4];
};
struct Third_140528000
{
    int a00[0x34];
};
struct Visit_140528000
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
};
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

template <class T> using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
using View_140528000 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140528000, Second_140528000, Third_140528000>;
template<> template<> void View_140528000::each(Visit_140528000) const;   // 0x0000000140528000

// One registry: each pool getter keeps the class it was verified under.
struct Registry_140523940
{
    Storage<First_140528000>& sub_000000014051FA00();   // 0x000000014051FA00
};
struct Registry_140511600
{
    Storage<Second_140528000>& Assure();   // 0x0000000140511600
};
struct Registry_140175400
{
    Storage<Third_140528000>& Assure();   // 0x0000000140175400
};
struct Object_140953100;
void sub_0000000140E80C40(Object_140953100* pObject, int nFlags);   // 0x0000000140E80C40
struct Target_1405059B0
{
    char pad00[0x10];
    Object_140953100* pOwner;                // 0x10
};
struct Component_1404DD2E0
{
    Target_1405059B0* pNode;              // 0x00
};
struct Registry_1404DA110;
enum class Entity : unsigned int {};
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity);   // 0x00000001404DD2E0

struct World_1405059B0
{
    char pad00[0x70];
    entt::registry* pRegistry;              // 0x70
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Queue_1405059B0
{
    void* pAllocator;                       // 0x00
    entt::entity** ppBlocks;                // 0x08
    unsigned long long nBlocks;             // 0x10
    unsigned long long nFirst;              // 0x18
    unsigned long long nSize;               // 0x20

    entt::entity& Front() { return ppBlocks[(nFirst >> 4) & (nBlocks - 1)][nFirst & 15]; }
    void PopFront() { --nSize; ++nFirst; }
};
struct Room_1405059B0
{
    char pad0000[0xFE8];
    Queue_1405059B0 tQueue;                 // 0xFE8
};
void sub_0000000140505B80(Room_1405059B0* pRoom);   // 0x0000000140505B80
void sub_00000001404F9920(Room_1405059B0* pRoom);   // 0x00000001404F9920
void sub_00000001405057E0();   // 0x00000001405057E0
// iblis: differs the callee never reads its parameter, and the value given here isn't known

// 0x00000001405059B0
bool sub_00000001405059B0(Room_1405059B0** ppRoom)
{
    sub_0000000140505B80(*ppRoom);
    Room_1405059B0* const pRoom = *ppRoom;
    {
        entt::registry*& pRegistry = static_cast<World_1405059B0*>(sub_000000014066B4D0())->pRegistry;
        entt::registry** ppRegistry = &pRegistry;
        void* const p = pRegistry;
        auto& tFirst = static_cast<Registry_140523940*>(p)->sub_000000014051FA00();
        auto& tSecond = static_cast<Registry_140511600*>(p)->Assure();
        auto& tThird = static_cast<Registry_140175400*>(p)->Assure();
        const View_140528000 tView(tFirst, tSecond, tThird);
        tView.each(Visit_140528000{ pRoom, &ppRegistry });
    }
    sub_00000001404F9920(*ppRoom);
    Room_1405059B0* const pLast = *ppRoom;
    while (pLast->tQueue.nSize > 8)
    {
        entt::registry*& pRegistry = static_cast<World_1405059B0*>(sub_000000014066B4D0())->pRegistry;
        const entt::entity nEntity = pLast->tQueue.Front();
        if (pRegistry->valid(nEntity))
        {
            Component_1404DD2E0* const pComponent = sub_00000001404DD2E0(reinterpret_cast<Registry_1404DA110*>(pRegistry), (Entity)nEntity);
            if (pComponent && pComponent->pNode->pOwner)
                sub_0000000140E80C40(pComponent->pNode->pOwner, 0);
        }
        pLast->tQueue.PopFront();
    }
    sub_00000001405057E0();
    return true;
}
