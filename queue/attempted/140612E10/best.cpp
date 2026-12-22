// 0x0000000140612E10  EnTT emplace of a copy of a 0x18-byte component holding a counted reference
#include <new>
#include <intrin.h>
struct Delegate_140612E10
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

void sub_0000000140950CC0(void* pOwned);   // 0x0000000140950CC0
// iblis: differs the object to release is passed here; units that only take its address declare it without parameters

struct Counted_140612E10
{
    char pad00[0xC4];
    long volatile nRefs;        // 0xC4
};

struct Component_140612E10
{
    Counted_140612E10* pObject; // 0x00
    int n08;                    // 0x08
    int n0C;                    // 0x0C
    int n10;                    // 0x10

    Component_140612E10(const Component_140612E10& tOther)
        : pObject(tOther.pObject), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefs, 1);
    }
    Component_140612E10(Component_140612E10&& tOther) noexcept
        : pObject(tOther.pObject), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10)
    {
        tOther.pObject = nullptr;
    }
    ~Component_140612E10()
    {
        if (pObject)
            sub_0000000140950CC0(pObject);
    }
};

struct Vector_140612E10
{
    Component_140612E10* pBegin;
    Component_140612E10* pEnd;
    Component_140612E10* pCapacity;

    Component_140612E10* Reallocate(Component_140612E10* pWhere, Component_140612E10&& tValue);   // 0x0000000140613C30
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_1401B15C0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    char _unk0x10[0x28];
    Vector_140612E10 tValues;               // 0x38
    Delegate_140612E10* pBegin;             // 0x50
    Delegate_140612E10* pEnd;               // 0x58
};

struct Registry_1401B15C0
{
    Pool_1401B15C0& sub_000000014058F9C0();   // 0x000000014058F9C0
};

void sub_00000001405394F0(Pool_1401B15C0* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a copy of tValue for nEntity, tells the delegates and returns the component.
// 0x0000000140612E10
Component_140612E10* sub_0000000140612E10(Registry_1401B15C0* pRegistry, unsigned int nEntity, const Component_140612E10& tValue)
{
    Pool_1401B15C0* pPool = &pRegistry->sub_000000014058F9C0();
    {
        Component_140612E10 tNew(tValue);
        Vector_140612E10* v = &pPool->tValues;
        if (pPool->tValues.pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_140612E10(static_cast<Component_140612E10&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_140612E10&&>(tNew));
    }
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140612E10* pEnd = pPool->pEnd;
    for (Delegate_140612E10* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
