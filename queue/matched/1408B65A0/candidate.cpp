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
};
struct Object_1408B2290;
struct Weak_1408B2290
{
    Object_1408B2290* pObject;              // 0x00
    RefCount* pCounts;                      // 0x08

    Weak_1408B2290(const Weak_1408B2290& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts)
            _InterlockedExchangeAdd(&pCounts->nWeaks, 1);
    }
    ~Weak_1408B2290()
    {
        RefCount* const p = pCounts;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};
struct Data_1408B65A0
{
    float f00[10];
};
struct Entry_1408B2290
{
    Weak_1408B2290 tWeak;                   // 0x00
    float f10;                              // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    Data_1408B65A0 t18;                     // 0x18

    Entry_1408B2290(const Entry_1408B2290& t) = default;
};
struct Component_1408B2290
{
    Entry_1408B2290* pFirst;                // 0x00
    unsigned long long nCount;              // 0x08
    char a10[0x408];

    Entry_1408B2290* begin() { return pFirst; }
    Entry_1408B2290* end() { return pFirst + nCount; }
    void clear()
    {
        Entry_1408B2290* const pEnd = pFirst + nCount;
        for (Entry_1408B2290* p = pFirst; p != pEnd; ++p)
            p->~Entry_1408B2290();
        nCount = 0;
    }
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
struct Dispatcher_1408B64B0
{
    // iblis: differs the argument is the list entry, whose first member the callee reads; the entity goes as an int there
    void sub_00000001408B64B0(const Entry_1408B2290& t, Entity nEntity);   // 0x00000001408B64B0
};

// Hands each entry of the entity's list to the dispatcher, then empties the list.
// 0x00000001408B65A0
void sub_00000001408B65A0(Dispatcher_1408B64B0* pThis, Entity nEntity)
{
    Registry_140536710* const pRegistry = static_cast<Registry_140536710*>(sub_000000014066B4D0());
    if (Component_1408B2290* const pComponent = pRegistry->TryGet(nEntity))
    {
        for (const Entry_1408B2290 t : *pComponent)
            pThis->sub_00000001408B64B0(t, nEntity);
        pComponent->clear();
    }
}
