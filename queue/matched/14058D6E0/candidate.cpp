extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
#include <new>
struct Delegate_14058D6E0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

// The 0x30-byte component, default-constructed with its handles unset (-1) and its two timers at -1.0.
struct Component_14058D6E0
{
    char aData[0x18];
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    float f24;                          // 0x24
    bool b28;                           // 0x28
    float f2C;                          // 0x2C

    Component_14058D6E0() : aData(), n18(-1), n1C(0), n20(2), f24(-1.0f), b28(false), f2C(-1.0f) {}
};

struct Vector_14058D6E0
{
    Component_14058D6E0* pBegin;
    Component_14058D6E0* pEnd;
    Component_14058D6E0* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct PoolView_14058D6E0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14058D6E0 tValues;           // 0x38
    Delegate_14058D6E0* pBegin;         // 0x50
    Delegate_14058D6E0* pEnd;           // 0x58
};

struct Pool_1404DA110;
struct Registry_1404DA110
{
    Pool_1404DA110& Assure();   // 0x00000001404DA110
};

// noalias: the link had this function's body and knew that it keeps no pointer to the new value
__declspec(noalias) void sub_000000014058E370(Vector_14058D6E0* pVector, Component_14058D6E0* pWhere, Component_14058D6E0* pValue);   // 0x000000014058E370
void sub_00000001404CAC50(PoolView_14058D6E0* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// std::vector::push_back(T&&).
inline void PushBack_14058D6E0(Vector_14058D6E0* pVector, Component_14058D6E0&& tValue)
{
    Component_14058D6E0* pWhere = pVector->pEnd;
    if (pWhere != pVector->pCapacity)
    {
        *pWhere = tValue;
        ++pVector->pEnd;
        return;
    }
    sub_000000014058E370(pVector, pWhere, &tValue);
}

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the new component.
// 0x000000014058D6E0
Component_14058D6E0* sub_000000014058D6E0(Registry_1404DA110* pRegistry, unsigned int nEntity)
{
    PoolView_14058D6E0* pPool = reinterpret_cast<PoolView_14058D6E0*>(&pRegistry->Assure());
    {
        Component_14058D6E0 tNew;
        Vector_14058D6E0* v = &pPool->tValues;
        if (v->pEnd != v->pCapacity)
        {
            ::new ((void*)v->pEnd) Component_14058D6E0(static_cast<Component_14058D6E0&&>(tNew));
            ++pPool->tValues.pEnd;
        }
        else
            sub_000000014058E370(v, v->pEnd, &tNew);
    }
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_14058D6E0* pEnd = pPool->pEnd;
    for (Delegate_14058D6E0* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
