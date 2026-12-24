#include <new>
struct Delegate_14080B930
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

void Release(void* pOwned);   // 0x00000001408DF3D0
// iblis: differs the buffer to free is passed here; units that only take its address declare it without parameters

struct Component_14080B930
{
    void* pOwned; unsigned long long p08; int n10;
    Component_14080B930() : pOwned(nullptr), p08(0), n10(0) {}
    Component_14080B930(void* a, unsigned long long b, int c) : pOwned(a), p08(b), n10(c) {}
    Component_14080B930(Component_14080B930&& tOther) noexcept
        : Component_14080B930(tOther.pOwned, tOther.p08, tOther.n10)
    {
        tOther.pOwned = nullptr;
    }
    ~Component_14080B930()
    {
        if (pOwned)
            Release(pOwned);
    }
};

struct Vector_14080B930
{
    Component_14080B930* pBegin;
    Component_14080B930* pEnd;
    Component_14080B930* pCapacity;

    Component_14080B930* Reallocate(Component_14080B930* pWhere, Component_14080B930&& tValue);   // 0x00000001405A4C40

    void PushBack(Component_14080B930&& tValue)
    {
        if (pEnd != pCapacity)
        {
            ::new ((void*)pEnd) Component_14080B930(static_cast<Component_14080B930&&>(tValue));
            ++pEnd;
        }
        else
            Reallocate(pEnd, static_cast<Component_14080B930&&>(tValue));
    }
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_140173C70
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    char _unk0x10[0x28];
    Vector_14080B930 tValues;               // 0x38
    Delegate_14080B930* pBegin;             // 0x50
    Delegate_14080B930* pEnd;               // 0x58
};

struct Registry_140173C70
{
    Pool_140173C70& sub_0000000140520FF0();   // 0x0000000140520FF0
};

void sub_00000001404CAC50(Pool_140173C70* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the component.
// 0x000000014080B930
Component_14080B930* sub_000000014080B930(Registry_140173C70* pRegistry, unsigned int nEntity)
{
    Pool_140173C70* pPool = &pRegistry->sub_0000000140520FF0();
    {
        Component_14080B930 tNew;
        Vector_14080B930* v = &pPool->tValues;
        if (pPool->tValues.pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_14080B930(static_cast<Component_14080B930&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_14080B930&&>(tNew));
    }
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_14080B930* pEnd = pPool->pEnd;
    for (Delegate_14080B930* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
