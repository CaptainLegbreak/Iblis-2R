// iblis: std:c++17
// Hands out the components of one kind: collects the entities that are asked for, then works through them until this
// frame's share is used up.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1407BAC50
{
    unsigned long long aData[50];
};
struct Request_1407BAC50
{
    int aData[32];
};
template <class T>
using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
using View_1407BAC50 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1407BAC50>;

struct Registry_1407BAC50
{
    Storage<Component_1407BAC50>& Assure();   // 0x00000001404CE0C0
    View_1407BAC50 View() { return { Assure() }; }
};
struct World_1407BAC50
{
    Storage<Request_1407BAC50>& Assure();   // 0x000000014053EFE0
};
struct Entry_1407BAC50;
struct Loader_1407BAC50
{
    Registry_1407BAC50* pRegistry;              // 0x00
    World_1407BAC50* pWorld;                    // 0x08
    Entry_1407BAC50* pEntries;                  // 0x10
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// A blz array with room for 64 entities in place; the capacity's top bit says that the buffer isn't from the allocator.
struct Array_1407BAC50
{
    entt::entity* pData;                        // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    entt::entity aBuffer[64];                   // 0x18
    __forceinline Array_1407BAC50() : pData(aBuffer), nSize(0), nCapacity(0x8000000000000040ull) {}
    __forceinline ~Array_1407BAC50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            entt::entity* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    entt::entity* begin() const { return pData; }
    entt::entity* end() const { return pData + nSize; }
};
// The functor each() calls: the loader, where its search goes on, and the list that it fills.
struct Visit_1407BAC50
{
    Loader_1407BAC50* pLoader;                  // 0x00
    Entry_1407BAC50** ppNext;                   // 0x08
    Array_1407BAC50* const* ppList;             // 0x10

    void operator()(entt::entity entity, Component_1407BAC50& tComponent) const;   // 0x00000001407C68A0
};
extern int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
extern int g_0000000141C1C378;   // 0x0000000141C1C378
bool sub_00000001407B82E0(World_1407BAC50* pWorld, entt::entity nEntity, const Request_1407BAC50& tRequest);   // 0x00000001407B82E0
inline bool Handle(World_1407BAC50* pWorld, entt::entity nEntity, const Request_1407BAC50& tRequest, int bAlways)
{
    if (!bAlways && g_0000000141C1C378 <= 0)
        return false;
    if (sub_00000001407B82E0(pWorld, nEntity, tRequest))
        --g_0000000141C1C378;
    return true;
}

// 0x00000001407BAC50
void sub_00000001407BAC50(Loader_1407BAC50* pLoader)
{
    Array_1407BAC50 tList;
    Array_1407BAC50* const pList = &tList;
    Entry_1407BAC50* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1407BAC50{ pLoader, &pNext, &pList });
    for (const entt::entity nEntity : tList)
    {
        if (!Handle(pLoader->pWorld, nEntity, pLoader->pWorld->Assure().get(nEntity), g_0000000141E0CEE8))
            break;
    }
}
