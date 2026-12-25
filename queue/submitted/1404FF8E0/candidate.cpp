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
    bool TryAddUse()
    {
        long n;
        do
        {
            n = nUses;
            if (!n)
                return false;
        } while (_InterlockedCompareExchange(&nUses, n + 1, n) != n);
        return true;
    }
};
struct SharedPtr_1400869B0;
// non-original: noalias on the callee, so that the object pointer read back is kept in a register
__declspec(noalias)  SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared& operator=(Shared&& t)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&t));
        return *this;
    }
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared()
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
struct Object_1404FF8E0;
struct Instance_1404FF8E0
{
    char a00[0x50];
    int a50[2];                             // 0x50
    bool bReady;                            // 0x58
};
struct Item_1404FF8E0
{
    int nType;                              // 0x00
    char a04[0xC];
    Instance_1404FF8E0* pInstance;          // 0x10
    char a18[0xC0];
    unsigned long long nGuid;               // 0xD8
};
struct Owner_1404EB430
{
    char a00[1];

    Shared<Object_1404FF8E0> sub_00000001404EB430(unsigned long long nId, bool bFilter, int nUnused);   // 0x00000001404EB430
    void sub_00000001404DD910(Shared<Object_1404FF8E0> tObject, struct Param_1404FF8E0* pParam, Item_1404FF8E0* pItem);   // 0x00000001404DD910
    __forceinline Shared<Object_1404FF8E0> Find(const Item_1404FF8E0* pItem)
    {
        Shared<Object_1404FF8E0> tObject;
        tObject = sub_00000001404EB430(pItem->nGuid, true, 0);   // non-original: 0 stands for a value that the callee never reads
        return tObject;
    }
};
struct Param_1404FF8E0;
struct Event_1404FF8E0
{
    void* p00;                              // 0x00
    Item_1404FF8E0* pItem;                  // 0x08
};
struct Handler_1404FF8E0
{
    Owner_1404EB430* pOwner;                // 0x00
    Param_1404FF8E0** ppParam; // 0x08

    void operator()(void* p, const Event_1404FF8E0& tEvent) const;
};

// Applies the event to the object that stands for the item, for items of type 3 whose instance is ready.
// 0x00000001404FF8E0
void Handler_1404FF8E0::operator()(void* p, const Event_1404FF8E0& tEvent) const
{
    Item_1404FF8E0* const pItem = tEvent.pItem;
    if (!pItem)
        return;
    if (pItem->nType != 3)
        return;
    Instance_1404FF8E0* pInstance = pItem->pInstance;
    if (!pInstance)
        return;
    if (!pInstance->bReady)
        return;
    int& tData = *pInstance->a50;
    if (!&tData)
        return;
    const Shared<Object_1404FF8E0> tObject = pOwner->Find(pItem);
    Owner_1404EB430* const pTarget = pOwner;
    Param_1404FF8E0* const* const pp = ppParam;
    pTarget->sub_00000001404DD910(tObject, *pp, pItem);
}
