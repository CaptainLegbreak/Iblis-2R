// iblis: std:c++17
#include <atomic>
#include <cstdint>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// A component without data: it only marks the entities it is on.
struct Tag_1409270D0 {};

struct Pool_1405A9A80;
struct Registry_1405A9A80
{
    Pool_1405A9A80& Assure();   // 0x00000001405A9A80

    // EnTT: basic_registry::emplace_or_replace<Component>, from the published header; the pool comes from the
    // out-of-line assure.
    __forceinline void EmplaceOrReplace(const entt::entity nEntity)
    {
        auto* pPool = reinterpret_cast<entt::storage_traits<entt::entity, Tag_1409270D0>::storage_type*>(&Assure());
        entt::registry& tRegistry = reinterpret_cast<entt::registry&>(*this);
        if (pPool->contains(nEntity))
            pPool->patch(tRegistry, nEntity);
        else
            pPool->emplace(tRegistry, nEntity);
    }
};
void* sub_00000001406DB100();   // 0x00000001406DB100

struct RefCount_1409270D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            int nOld = nWeaks.fetch_sub(1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_1409270D0
{
    void* p;                                // 0x00
    RefCount_1409270D0* pRep;               // 0x08

    Shared_1409270D0(const Shared_1409270D0& t);
    __forceinline ~Shared_1409270D0()
    {
        if (pRep)
            pRep->Release();
    }
};

// The optional last argument's value; the caller below has none to give.
struct Bounds_1409270D0
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    void* pUnk20;                           // 0x20
};

// What the bounds are part of; nothing here sets any of it.
struct Placement_1409270D0
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    Bounds_1409270D0 tBounds;               // 0x10
};

struct Object_1409270D0
{
    void Attach(entt::entity nEntity, const Shared_1409270D0& tShared, const Bounds_1409270D0& tBounds, bool bHasBounds);   // 0x0000000140923B20
};

// Marks the entity with the component that has no data, then attaches the shared resource to it without any bounds.
// 0x00000001409270D0
void sub_00000001409270D0(Object_1409270D0* pThis, Shared_1409270D0 tShared, entt::entity nEntity)
{
    ((Registry_1405A9A80*)sub_00000001406DB100())->EmplaceOrReplace(nEntity);
    Placement_1409270D0 tPlacement;
    pThis->Attach(nEntity, tShared, tPlacement.tBounds, false);
}
