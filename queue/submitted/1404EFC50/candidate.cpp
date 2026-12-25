// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

enum class Entity : unsigned int {};

struct RefCount
{
    virtual ~RefCount();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long n = nUses;
        while (n)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
};
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
struct EntityList
{
    char a00[0x10];
    const Entity* pEntities;                // 0x10
    unsigned long long nCount;              // 0x18
};
struct SharedList
{
    EntityList* pObject;                    // 0x00
    RefCount* pCounts;                      // 0x08

    SharedList(const SharedList& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    ~SharedList()
    {
        RefCount* const p = pCounts;
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};

struct ListNode
{
    ListNode* pNext;                        // 0x00
    unsigned int nKey;                      // 0x08
    SharedList tList;                       // 0x10
};
static inline unsigned long long Hash(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}
struct ListMap
{
    unsigned long long nBuckets;            // 0x00
    ListNode** ppBuckets;                   // 0x08

    ListNode* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        ListNode** pp = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (ListNode* p = *pp; p; p = *pp)
        {
            if (nKey == p->nKey)
                break;
            pp = &p->pNext;
        }
        return *pp;
    }
};
struct Instance_1407CCF60;
void sub_0000000140E80E20(Instance_1407CCF60* pInstance, bool b);   // 0x0000000140E80E20
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Node_1408BC4F0
{
    char a00[0x10];
    Instance_1407CCF60* pInstance;          // 0x10
    char a18[4];
    bool b1C;                               // 0x1C

    void Set1C(bool b)
    {
        b1C = b;
        Instance_1407CCF60*& r = pInstance;
        if (r)
            sub_0000000140E80E20(r, b);
    }
};
struct Component_1404EFC50
{
    Node_1408BC4F0* pNode;                  // 0x00
    char a08[0x28];
};
using Pool_1404EFC50 = entt::basic_storage<Entity, Component_1404EFC50>;
struct Registry_1404DA110
{
    Pool_1404EFC50& Assure();   // 0x00000001404DA110
};
struct Unit_1404EFC50
{
    int nType;                              // 0x00
    char a04[0x38];
    int n3C;                                // 0x3C
    char a40[0x68];
    unsigned int nGuid;                     // 0xA8
    char aAC[4];
    Unit_1404EFC50* pNext;                  // 0xB0
};
struct Translation_1404EFC50
{
    char a000[0xF58];
    ListMap tLists;                         // 0xF58
};

// Hands a flag of each unit in the chain on to what its entities play.
// 0x00000001404EFC50
void sub_00000001404EFC50(Translation_1404EFC50* pThis, void* pUnused, Unit_1404EFC50* pUnit)
{
    Registry_1404DA110* const pRegistry = static_cast<Registry_1404DA110*>(sub_000000014066B4D0());
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (pUnit->nType == 8)
        {
            if (const ListNode* const pNode = pThis->tLists.Find(pUnit->nGuid))
            {
                const SharedList tList(pNode->tList);
                const EntityList& t = *tList.pObject;
                const Entity* const pEnd = t.pEntities + t.nCount;
                for (const Entity* p = t.pEntities; p != pEnd; ++p)
                {
                    const Entity nEntity = *p;
                    const bool b = pUnit->n3C != 0;
                    Pool_1404EFC50* const pPool = &pRegistry->Assure();
                    Component_1404EFC50* const pComponent = pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
                    if (pComponent)
                        pComponent->pNode->Set1C(b);
                }
            }
        }

    }
}
