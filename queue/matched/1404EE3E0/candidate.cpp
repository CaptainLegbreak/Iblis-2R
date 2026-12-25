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
    // non-original: an empty loop that vanishes; it only changes how often the optimizer goes round, which decides the order of operands
    for (int nTwice = 0; nTwice < 2; ++nTwice) {}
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

    ListNode* Find(const unsigned int& nKeyRef) const
    {
        if (!ppBuckets)
            return nullptr;
        const unsigned int nKey = nKeyRef;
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
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Component_1404EE3E0
{
    char a00[0x20];
};
using Pool_1404EE3E0 = entt::basic_storage<Entity, Component_1404EE3E0>;
struct Registry_140522090
{
    Pool_1404EE3E0& Assure();   // 0x0000000140522090
};
struct Unit_1404EE3E0
{
    int nType;                              // 0x00
    int nClass;                             // 0x04
    char a08[0xA0];
    unsigned int nGuid;                     // 0xA8
    char aAC[4];
    Unit_1404EE3E0* pNext;                  // 0xB0
};
struct Entry_1404EE3E0
{
    char a00[0x20];
    unsigned int nGuid;                     // 0x20
    int n24;                                // 0x24
};
struct Translation_1404EE3E0
{
    char a000[0xF58];
    ListMap tLists;                         // 0xF58
    char aF68[0xD8];
    const Entry_1404EE3E0* pEntries;        // 0x1040
    unsigned long long nEntries;            // 0x1048

    bool IsQueued(const unsigned int& nGuid) const
    {
        const Entry_1404EE3E0* const pEnd = pEntries + nEntries;
        for (const Entry_1404EE3E0* p = pEntries; p != pEnd; ++p)
        {
            if (p->nGuid == nGuid)
                return true;
        }
        return false;
    }
};

// Tells whether any unit of the chain still has something that plays, or waits to be made.
// 0x00000001404EE3E0
bool sub_00000001404EE3E0(Translation_1404EE3E0* pThis, Unit_1404EE3E0* pUnit)
{
    Registry_140522090* const pRegistry = static_cast<Registry_140522090*>(sub_000000014066B4D0());
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (const ListNode* const pNode = pThis->tLists.Find(pUnit->nGuid))
        {
            const SharedList tList(pNode->tList);
            const EntityList& t = *tList.pObject;
            const Entity* const pEnd = t.pEntities + t.nCount;
            for (const Entity* p = t.pEntities; p != pEnd; ++p)
            {
                const Entity nEntity = *p;
                Pool_1404EE3E0* const pPool = &pRegistry->Assure();
                Component_1404EE3E0* const pComponent = pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
                if (pComponent)
                    return true;
            }
        }
        else
        {
            if (pThis->IsQueued(pUnit->nGuid))
                return true;
            sub_0000000140B57020("UnitTranslation", 4, "<>", 0,
                "Trying to get status of an overlay instance that doesn't exist in the translation layer. Class: %d. Guid: %lu", pUnit->nClass, pUnit->nGuid);
        }
    }
    return false;
}
