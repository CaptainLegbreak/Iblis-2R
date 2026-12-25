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
struct Object_1408B2290;
struct Shared_1408B2290
{
    Object_1408B2290* pObject;              // 0x00
    RefCount* pCounts;                      // 0x08

    Shared_1408B2290() : pObject(nullptr), pCounts(nullptr) {}
    Shared_1408B2290(const Shared_1408B2290& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared_1408B2290()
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
struct Weak_1408B2290
{
    Object_1408B2290* pObject;              // 0x00
    RefCount* pCounts;                      // 0x08

    __forceinline Shared_1408B2290 Lock() const
    {
        Shared_1408B2290 t;
        RefCount* const p = pCounts;
        if (p && p->TryAddUse())
        {
            t.pObject = pObject;
            t.pCounts = p;
        }
        return t;
    }
};
struct Entry_1408B2290
{
    Weak_1408B2290 tWeak;                   // 0x00
    char a10[0x30];
};
struct Component_1408B2290
{
    Entry_1408B2290* pFirst;                // 0x00
    unsigned long long nCount;              // 0x08
    char a10[0x408];

    Entry_1408B2290* begin() { return pFirst; }
    Entry_1408B2290* end() { return pFirst + nCount; }
};
using Pool_140536710 = entt::basic_storage<Entity, Component_1408B2290>;
struct Registry_140536710
{
    __forceinline Component_1408B2290* TryGet(const Entity n)
    {
        Pool_140536710* const p = &Assure();
        if (!p->contains(n))
            return nullptr;
        return &p->get(n);
    }
    Pool_140536710& Assure();   // 0x0000000140536710
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct IsObject_1408B2290
{
    Shared_1408B2290 tShared;

    __forceinline bool operator()(const Entry_1408B2290& t) const { return t.tWeak.Lock().pObject == tShared.pObject; }
};
template <class It, class Pred> __forceinline It FindIf(It it, It itEnd, Pred tPred)
{
    while (it != itEnd && !tPred(*it))
        ++it;
    return it;
}
template <class Pred> __forceinline bool Contains(Component_1408B2290& t, const Pred& tPred)
{
    const auto it = FindIf(t.begin(), t.end(), tPred);
    return it != t.end();
}

// Tells whether the entity's list holds the object.
// 0x00000001408B2290
bool sub_00000001408B2290(Entity nEntity, const Shared_1408B2290& tShared)
{
    Registry_140536710* const pRegistry = static_cast<Registry_140536710*>(sub_000000014066B4D0());
    Component_1408B2290* const pComponent = pRegistry->TryGet(nEntity);
    bool b = false;
    if (pComponent)
        b = Contains(*pComponent, IsObject_1408B2290{ tShared });
    return b;
}
