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
struct Object_1404E8BB0
{
    char a00[0xA8];
    Entity nEntity;                         // 0xA8
};
struct Value_1404E8BB0;
// The handle that any shared object can be put in.
struct Handle_140170660
{
    void* pObject;                          // 0x00
    RefCount* pControl;                     // 0x08

    Handle_140170660 Copy() const
    {
        Handle_140170660 t;
        t.pControl = pControl;
        t.pObject = pObject;
        if (t.pControl && !t.pControl->AddUse())
            t.pObject = nullptr;
        return t;
    }
    Handle_140170660& operator=(const Handle_140170660& tOther);
};
// Its body stands here because the original's callers know that it keeps no pointer to its argument.
// 0x0000000140170660
__declspec(noinline) Handle_140170660& Handle_140170660::operator=(const Handle_140170660& tOther)
{
    const Handle_140170660 tNew = tOther.Copy();
    pObject = tNew.pObject;
    void* const* const ppControl = reinterpret_cast<void* const*>(&pControl);
    RefCount* const pOld = static_cast<RefCount*>(*ppControl);
    pControl = tNew.pControl;
    if (pOld && Decrement(&pOld->nUses) == 0)
    {
        pOld->Destroy();
        if (Decrement(&pOld->nWeaks) == 0)
            pOld->DeleteThis();
    }
    return *this;
}
struct Node_1404E8BB0
{
    Node_1404E8BB0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};
struct Map_14050DDD0
{
    unsigned long long nBuckets;            // 0x00
    Node_1404E8BB0** ppBuckets;             // 0x08

    static unsigned long long Hash(unsigned long long n)
    {
        n ^= n >> 33;
        n *= 0xff51afd7ed558ccdull;
        n ^= n >> 33;
        n *= 0xc4ceb9fe1a85ec53ull;
        n ^= n >> 33;
        return n;
    }
    Node_1404E8BB0* Find(const unsigned long long& nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_1404E8BB0** pp = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1404E8BB0* p = *pp; p && nKey != p->nKey; p = *pp)
            pp = &p->pNext;
        return *pp;
    }
    Handle_140170660* Get(const unsigned long long& nKey);   // 0x000000014050DDD0
};
struct World_1404E8BB0
{
    Map_14050DDD0& sub_00000001404E84A0(const Entity nEntity);   // 0x00000001404E84A0
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Owner_1404EB430
{
    char a00[1];

    Shared<Object_1404E8BB0> sub_00000001404EB430(unsigned long long nId, bool bFilter, int nUnused);   // 0x00000001404EB430
};
static __forceinline void Set(const Shared<Object_1404E8BB0>& tObject, const unsigned long long nKey, const Shared<Value_1404E8BB0> tValue)
{
    const unsigned long long nK = nKey;
    if (tObject.pObject)
    {
        Map_14050DDD0& tMap = static_cast<World_1404E8BB0*>(sub_000000014066B4D0())->sub_00000001404E84A0(tObject.pObject->nEntity);
        if (tMap.Find(nK))
            *tMap.Get(nKey) = reinterpret_cast<const Handle_140170660&>(tValue);
    }
}
struct Callable_1404E8BB0
{
    Owner_1404EB430* pOwner;                // 0x00
    unsigned long long nId;                 // 0x08
    unsigned long long nKey;                // 0x10

    void operator()(Shared<Value_1404E8BB0> tValue) const;
};

// Gives the object's entry for the key its new value, if the object and the entry are there.
// 0x00000001404E8BB0
void Callable_1404E8BB0::operator()(Shared<Value_1404E8BB0> tValue) const
{
    const unsigned long long nKey = this->nKey;
    Set(pOwner->sub_00000001404EB430(nId, true, 1), nKey, tValue);   // non-original: 1 stands for a value that the callee never reads
}
