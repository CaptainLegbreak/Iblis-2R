#include <new>
struct Delegate_14087CB40
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

void sub_0000000140950CC0(void* pOwned);   // 0x0000000140950CC0
// iblis: differs the buffer to free is passed here; units that only take its address declare it without parameters

struct Component_14087CB40
{
    void* pOwned; unsigned long long p08; int n10;
    Component_14087CB40() : pOwned(nullptr), p08(0), n10(0) {}
    Component_14087CB40(void* a, unsigned long long b, int c) : pOwned(a), p08(b), n10(c) {}
    Component_14087CB40(Component_14087CB40&& tOther) noexcept
        : Component_14087CB40(tOther.pOwned, tOther.p08, tOther.n10)
    {
        tOther.pOwned = nullptr;
    }
    ~Component_14087CB40()
    {
        if (pOwned)
            sub_0000000140950CC0(pOwned);
    }
};

struct Vector_14087CB40
{
    Component_14087CB40* pBegin;
    Component_14087CB40* pEnd;
    Component_14087CB40* pCapacity;

    Component_14087CB40* Reallocate(Component_14087CB40* pWhere, Component_14087CB40&& tValue);   // 0x0000000140613C30

    void PushBack(Component_14087CB40&& tValue)
    {
        if (pEnd != pCapacity)
        {
            ::new ((void*)pEnd) Component_14087CB40(static_cast<Component_14087CB40&&>(tValue));
            ++pEnd;
        }
        else
            Reallocate(pEnd, static_cast<Component_14087CB40&&>(tValue));
    }
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_1401B15C0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    char _unk0x10[0x28];
    Vector_14087CB40 tValues;               // 0x38
    Delegate_14087CB40* pBegin;             // 0x50
    Delegate_14087CB40* pEnd;               // 0x58
};

struct Registry_1401B15C0
{
    Pool_1401B15C0& sub_000000014058F9C0();   // 0x000000014058F9C0
};

void sub_00000001405394F0(Pool_1401B15C0* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds an empty component for nEntity, tells the delegates and returns the component.
// 0x000000014087CB40
Component_14087CB40* sub_000000014087CB40(Registry_1401B15C0* pRegistry, unsigned int nEntity)
{
    Pool_1401B15C0* pPool = &pRegistry->sub_000000014058F9C0();
    {
        Component_14087CB40 tNew;
        Vector_14087CB40* v = &pPool->tValues;
        if (pPool->tValues.pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_14087CB40(static_cast<Component_14087CB40&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_14087CB40&&>(tNew));
    }
    sub_00000001405394F0(pPool, nEntity);
    Delegate_14087CB40* pEnd = pPool->pEnd;
    for (Delegate_14087CB40* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
