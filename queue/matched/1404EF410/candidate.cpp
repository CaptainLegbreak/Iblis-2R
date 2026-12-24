struct Delegate_1404EF410
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 12-byte component, value-initialised when added.
#include <new>
#pragma pack(push, 4)
struct Pair_1404EF410 { double a[1]; };
struct Component_1404EF410
{
    Pair_1404EF410 p;                   // 0x00
    int n;                              // 0x08

    Component_1404EF410() : p(), n(0) {}
    Component_1404EF410(const Pair_1404EF410& a, int b) : p(a), n(b) {}
    Component_1404EF410(Component_1404EF410&& tOther) noexcept : Component_1404EF410(tOther.p, tOther.n) {}
};
#pragma pack(pop)

struct Vector_1404EF410
{
    Component_1404EF410* pBegin;
    Component_1404EF410* pEnd;
    Component_1404EF410* pCapacity;

    Component_1404EF410* Reallocate(Component_1404EF410* pWhere, Component_1404EF410&& tValue);   // 0x0000000140547440
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_1404EF410
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1404EF410 tValues;           // 0x38
    Delegate_1404EF410* pBegin;         // 0x50
    Delegate_1404EF410* pEnd;           // 0x58
};

struct Registry_1404EF410
{
    Pool_1404EF410& Assure();   // 0x0000000140522F10
};

void sub_00000001404CAC50(Pool_1404EF410* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a value-initialised component for nEntity, tells the delegates and returns the component.
// 0x00000001404EF410
Component_1404EF410* sub_00000001404EF410(Registry_1404EF410* pRegistry, unsigned int nEntity)
{
    Pool_1404EF410* pPool = &pRegistry->Assure();
    {
        Component_1404EF410 tNew;
        Vector_1404EF410* v = &pPool->tValues;
        if (v->pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_1404EF410(static_cast<Component_1404EF410&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_1404EF410&&>(tNew));
    }
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1404EF410* pEnd = pPool->pEnd;
    for (Delegate_1404EF410* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
