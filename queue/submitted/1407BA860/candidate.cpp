// iblis: std:c++17
// Hands out the components of one kind: collects the entities that are asked for, then works through them until this
// frame's share is used up.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1407BA860
{
    unsigned long long aData[37];
};
struct Request_1407BB740
{
    int aData[8];
};
template <class T>
using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
using View_1407BA860 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1407BA860>;

struct Registry_1407BA860
{
    Storage<Component_1407BA860>& Assure();   // 0x0000000140695D60
    View_1407BA860 View() { return { Assure() }; }
};
struct Registry_1404DA110
{
    Storage<Request_1407BB740>& Assure();   // 0x0000000140522090
};
struct Entry_1407BA860;
struct Loader_1407BA860
{
    Registry_1407BA860* pRegistry;              // 0x00
    Registry_1404DA110* pWorld;                    // 0x08
    Entry_1407BA860* pEntries;                  // 0x10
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
struct Array_1407BA860
{
    entt::entity* pData;                        // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    entt::entity aBuffer[64];                   // 0x18
    __forceinline Array_1407BA860() : pData(aBuffer), nSize(0), nCapacity(0x8000000000000040ull) {}
    __forceinline ~Array_1407BA860()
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
struct Visit_1407BA860
{
    Loader_1407BA860* pLoader;                  // 0x00
    Entry_1407BA860** ppNext;                   // 0x08
    Array_1407BA860* const* ppList;             // 0x10

    void operator()(entt::entity entity, Component_1407BA860& tComponent) const;   // 0x00000001407C62F0
};
extern int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
int sub_00000001407BB740(Registry_1404DA110* pWorld, unsigned int nEntity, const Request_1407BB740& tRequest, int bAlways);   // 0x00000001407BB740

// 0x00000001407BA860
void sub_00000001407BA860(Loader_1407BA860* pLoader)
{
    Array_1407BA860 tList;
    Array_1407BA860* const pList = &tList;
    Entry_1407BA860* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1407BA860{ pLoader, &pNext, &pList });
    for (const entt::entity nEntity : tList)
    {
        if (!sub_00000001407BB740(pLoader->pWorld, (unsigned int)nEntity, pLoader->pWorld->Assure().get(nEntity), g_0000000141E0CEE8))
            break;
    }
}
