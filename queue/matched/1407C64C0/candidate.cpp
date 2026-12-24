// 0x00000001407C64C0  EnTT emplace of a default 0x20-byte component (owned pointer, value, counters, count 1)
#include <new>
struct Delegate_1407C64C0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

void Release(void* pOwned);   // 0x00000001408AAD30
// iblis: differs the object to release is passed here; units that only take its address declare it without parameters

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Vector3_1407C64C0
{
    float x;
    float y;
    float z;
};
struct Component_1407C64C0
{
    void* pOwned;               // 0x00
    Vector3_1407C64C0 tValue;     // 0x08
    int nValue14;                 // 0x14
    int nCount = 1;             // 0x18

    Component_1407C64C0() { memset(this, 0, 0x18); }
    Component_1407C64C0(Component_1407C64C0&& tOther) noexcept
        : pOwned(tOther.pOwned), tValue(tOther.tValue), nValue14(tOther.nValue14)
    {
        tOther.pOwned = nullptr;
    }
    ~Component_1407C64C0()
    {
        if (pOwned)
            Release(pOwned);
    }
};

struct Vector_1407C64C0
{
    Component_1407C64C0* pBegin;
    Component_1407C64C0* pEnd;
    Component_1407C64C0* pCapacity;

    __declspec(noalias) Component_1407C64C0* Reallocate(Component_1407C64C0* pWhere, Component_1407C64C0&& tValue);   // 0x00000001407C9CF0
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_140522090
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    char _unk0x10[0x28];
    Vector_1407C64C0 tValues;               // 0x38
    Delegate_1407C64C0* pBegin;             // 0x50
    Delegate_1407C64C0* pEnd;               // 0x58
};

struct Registry_140522090
{
    Pool_140522090& Assure();   // 0x0000000140522090
};

void sub_00000001404CAC50(Pool_140522090* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the component.
// 0x00000001407C64C0
Component_1407C64C0* sub_00000001407C64C0(Registry_140522090* pRegistry, unsigned int nEntity)
{
    Pool_140522090* pPool = &pRegistry->Assure();
    {
        Component_1407C64C0 tNew;
        Vector_1407C64C0* v = &pPool->tValues;
        if (pPool->tValues.pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_1407C64C0(static_cast<Component_1407C64C0&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_1407C64C0&&>(tNew));
    }
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1407C64C0* pEnd = pPool->pEnd;
    for (Delegate_1407C64C0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
