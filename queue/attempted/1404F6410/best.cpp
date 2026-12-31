// Sets everything going again that belongs to a group.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <atomic>
#include <intrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct RefCount
{
    virtual ~RefCount();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
struct EntityList_1404DD350
{
    char a00[0x10];
    const entt::entity* pEntities;          // 0x10
    unsigned long long nCount;              // 0x18
    char a20[0x88];
    entt::entity nMain;                     // 0xA8
};
struct SharedList_1404DD350
{
    EntityList_1404DD350* pObject;          // 0x00
    RefCount* pCounts;                      // 0x08

    __forceinline SharedList_1404DD350(const SharedList_1404DD350& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->IncrefNz())
            pObject = nullptr;
    }
    ~SharedList_1404DD350()
    {
        RefCount* const p = pCounts;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};
void sub_00000001404DD350(SharedList_1404DD350 tList, bool bMuted);   // 0x00000001404DD350

struct GroupEntry_1404F6410
{
    void* p00;                              // 0x00
    SharedList_1404DD350 tList;             // 0x08
};
struct Node_1404F6410
{
    Node_1404F6410* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    GroupEntry_1404F6410 tValue;            // 0x10
};
__forceinline unsigned long long HashKey(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}
struct Table_1404F6410
{
    unsigned long long nBuckets;            // 0x00
    Node_1404F6410** ppBuckets;             // 0x08

    __forceinline Node_1404F6410** FindLink(unsigned long long nKey)
    {
        Node_1404F6410** ppLink = &ppBuckets[(nBuckets - 1) & HashKey(nKey)];
        for (Node_1404F6410* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Node_1404F6410* Find(unsigned long long nKey) { return ppBuckets ? *FindLink(nKey) : nullptr; }
};

// A mark without data.
struct Paused_1404F6410 {};

struct Object_140D85F30
{
    char a00[0x90];
    float fScale;                           // 0x90

    void sub_0000000140D85F30(float fNewScale);   // 0x0000000140D85F30
};
struct Component_1404F6410
{
    char a00[0x10];
    Object_140D85F30* pController;          // 0x10
    char a18[0x48];
    float fScale;                           // 0x60
    char a64[0x1EC];
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Paused_1404F6410>::storage_type* entt::registry::assure<Paused_1404F6410>();   // 0x00000001405255E0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1404F6410>::storage_type* entt::registry::assure<Component_1404F6410>();   // 0x0000000140174060
// iblis: differs EnTT's own name for it
struct World_1404F6410
{
    char a000[0xF38];                       // 0x000
    Table_1404F6410 tGroups;                // 0xF38

    void Resume(unsigned long long nGroup, entt::registry& tRegistry);
};

// 0x00000001404F6410
void World_1404F6410::Resume(unsigned long long nGroup, entt::registry& tRegistry)
{
    Node_1404F6410* const pNode = tGroups.Find(nGroup);
    if (!pNode)
        return;
    SharedList_1404DD350 tList(pNode->tValue.tList);
    sub_00000001404DD350(tList, false);
    const entt::entity* const pEnd = tList.pObject->pEntities + tList.pObject->nCount;
    for (const entt::entity* p = tList.pObject->pEntities; p != pEnd; ++p)
        tRegistry.remove_if_exists<Paused_1404F6410>(*p);
    Component_1404F6410* const pComponent = tRegistry.try_get<Component_1404F6410>(tList.pObject->nMain);
    if (pComponent && pComponent->pController && pComponent->pController->fScale == 0.0f)
        pComponent->pController->sub_0000000140D85F30(pComponent->fScale);
}
