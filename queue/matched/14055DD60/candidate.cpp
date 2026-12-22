struct Delegate_14055DD60
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 12-byte component, value-initialised when added.
#include <new>
#pragma pack(push, 4)
struct Pair_14055DD60 { double a[1]; };
struct Component_14055DD60
{
    Pair_14055DD60 p;                   // 0x00
    int n;                              // 0x08

    Component_14055DD60() : p(), n(0) {}
    Component_14055DD60(const Pair_14055DD60& a, int b) : p(a), n(b) {}
    Component_14055DD60(Component_14055DD60&& tOther) noexcept : Component_14055DD60(tOther.p, tOther.n) {}
};
#pragma pack(pop)

struct Vector_14055DD60
{
    Component_14055DD60* pBegin;
    Component_14055DD60* pEnd;
    Component_14055DD60* pCapacity;

    Component_14055DD60* Reallocate(Component_14055DD60* pWhere, Component_14055DD60&& tValue);   // 0x00000001405B5F10
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_14055DD60
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14055DD60 tValues;           // 0x38
    Delegate_14055DD60* pBegin;         // 0x50
    Delegate_14055DD60* pEnd;           // 0x58
};

struct Registry_14055DD60
{
    Pool_14055DD60& Assure();   // 0x00000001405918A0
};

void sub_00000001405394F0(Pool_14055DD60* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a value-initialised component for nEntity, tells the delegates and returns the component.
// 0x000000014055DD60
Component_14055DD60* sub_000000014055DD60(Registry_14055DD60* pRegistry, unsigned int nEntity)
{
    Pool_14055DD60* pPool = &pRegistry->Assure();
    {
        Component_14055DD60 tNew;
        Vector_14055DD60* v = &pPool->tValues;
        if (v->pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_14055DD60(static_cast<Component_14055DD60&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_14055DD60&&>(tNew));
    }
    sub_00000001405394F0(pPool, nEntity);
    Delegate_14055DD60* pEnd = pPool->pEnd;
    for (Delegate_14055DD60* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
