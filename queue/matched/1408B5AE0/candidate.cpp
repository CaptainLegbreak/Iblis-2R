// iblis: std:c++17
#include <atomic>
#include <cstdint>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// A component without data: it only marks the entities it is on.
struct Tag_1408B5AE0 {};

struct Pool_14053B150;
struct Registry_14053B150
{
    Pool_14053B150& Assure();   // 0x000000014053B150

    // EnTT: basic_registry::emplace_or_replace<Component>, from the published header; the pool comes from the
    // out-of-line assure.
    __forceinline void EmplaceOrReplace(const entt::entity nEntity)
    {
        auto* pPool = reinterpret_cast<entt::storage_traits<entt::entity, Tag_1408B5AE0>::storage_type*>(&Assure());
        entt::registry& tRegistry = reinterpret_cast<entt::registry&>(*this);
        if (pPool->contains(nEntity))
            pPool->patch(tRegistry, nEntity);
        else
            pPool->emplace(tRegistry, nEntity);
    }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct RefCount_1408B5AE0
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

struct Shared_1408B5AE0
{
    void* p;                                // 0x00
    RefCount_1408B5AE0* pRep;               // 0x08

    Shared_1408B5AE0(const Shared_1408B5AE0& t);
    __forceinline ~Shared_1408B5AE0()
    {
        if (pRep)
            pRep->Release();
    }
};

// The optional last argument's value; the caller below has none to give.
struct Bounds_1408B5AE0
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    void* pUnk20;                           // 0x20
};

// What the bounds are part of; nothing here sets any of it.
struct Placement_1408B5AE0
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    Bounds_1408B5AE0 tBounds;               // 0x10
};

struct Object_1408B5AE0
{
    void Attach(entt::entity nEntity, const Shared_1408B5AE0& tShared, const Bounds_1408B5AE0& tBounds, bool bHasBounds);   // 0x00000001408B2530
};

// Marks the entity with the component that has no data, then attaches the shared resource to it without any bounds.
// 0x00000001408B5AE0
void sub_00000001408B5AE0(Object_1408B5AE0* pThis, Shared_1408B5AE0 tShared, entt::entity nEntity)
{
    ((Registry_14053B150*)sub_000000014066B4D0())->EmplaceOrReplace(nEntity);
    Placement_1408B5AE0 tPlacement;
    pThis->Attach(nEntity, tShared, tPlacement.tBounds, false);
}
