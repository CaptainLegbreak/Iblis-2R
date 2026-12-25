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
struct Owner_1408E9180;
struct WeakOwner_1408E9180
{
    Owner_1408E9180* pObject;               // 0x00
    RefCount* pCounts;                      // 0x08
};
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    template <class U> explicit Shared(const U& t) : pObject(nullptr), pCounts(t.pCounts)
    {
        if (pCounts) { if (pCounts->TryAddUse()) pObject = t.pObject; else pCounts = nullptr; }
    }
    ~Shared()
    {
        RefCount* const p = pCounts;
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy(); if (Decrement(&p->nWeaks) == 0) p->DeleteThis();
        }
    }
};

struct Component_1408E9180
{
    char a000[0x1E0];
    void* p1E0;                             // 0x1E0
};
using Pool_140539F80 = entt::basic_storage<Entity, Component_1408E9180>;
struct Registry_140539F80
{
    __forceinline Component_1408E9180* TryGet(const Entity n)
    {
        Pool_140539F80* const p = &Assure();
        return p->contains(n) ? &p->get(n) : nullptr;
    }
    Pool_140539F80& Assure();   // 0x0000000140539F80
};
struct Instance_1408E9180
{
    void* p00;                              // 0x00
    Registry_140539F80* pRegistry;          // 0x08
    const Entity* pEntities;                // 0x10
    unsigned long long nEntities;           // 0x18
    char a20[0x28];
    Entity nEntity;                         // 0x48

    const Entity* begin() const { return pEntities; }
    const Entity* end() const { return pEntities + nEntities; }
};
struct Counter_1408E9180
{
    int n00;                                // 0x00
    void* p08;                              // 0x08
};
struct World_1408E9180
{
    char a000[0x70];
    void* p070;                             // 0x70
    char a078[0xE0];
    WeakOwner_1408E9180 tOwner;             // 0x158

    Shared<Instance_1408E9180> sub_00000001408E9180(void* pArgument);
};
struct Registry_1408E9350;
bool sub_00000001408E9350(Registry_1408E9350* pRegistry, Entity nEntity, Counter_1408E9180* pCounter);   // 0x00000001408E9350
Shared<Instance_1408E9180> sub_00000001408E9470(const Shared<Owner_1408E9180>& tOwner, void*& pArgument);   // 0x00000001408E9470
void sub_0000000140676420(World_1408E9180* pWorld, Shared<Instance_1408E9180> tInstance, bool (*pfn)(Registry_1408E9350*, Entity, Counter_1408E9180*), const Counter_1408E9180& tCounter);   // 0x0000000140676420
void Release(void* pItem);   // 0x00000001408AAD30

// Makes an instance for the argument, has its entities made, and keeps the first one that holds the big component.
// 0x00000001408E9180
Shared<Instance_1408E9180> World_1408E9180::sub_00000001408E9180(void* pArgument)
{
    Shared<Instance_1408E9180> tResult = sub_00000001408E9470(Shared<Owner_1408E9180>(tOwner), pArgument);
    Counter_1408E9180 tCounter; tCounter.p08 = p070; tCounter.n00 = 0; sub_0000000140676420(this, tResult, &sub_00000001408E9350, tCounter);
    Instance_1408E9180* const pInstance = tResult.pObject;
    for (const Entity& nEntity : *pInstance)
    {
        if (Component_1408E9180* const pComponent = pInstance->pRegistry->TryGet(nEntity))
        {
            pInstance->nEntity = nEntity;
            if (pComponent->p1E0)
                Release(pComponent->p1E0);
            pComponent->p1E0 = nullptr;
            break;
        }
    }
    return tResult;
}
