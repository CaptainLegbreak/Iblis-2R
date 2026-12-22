// 0x0000000140837680  EnTT emplace of a default 0x20-byte component (owned pointer, value, counters, count 1)
#include <new>
struct Delegate_140837680
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

void sub_000000014091C340(void* pOwned);   // 0x000000014091C340
// iblis: differs the object to release is passed here; units that only take its address declare it without parameters

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Bytes4_140837680
{
    char a[4];
};

typedef Bytes4_140837680 T;
typedef double V;
struct Component_140837680
{
    void* pOwned;               // 0x00
    V fValue;              // 0x08
    int n10;                    // 0x10
    T t14;       // 0x14
    int nCount = 1;             // 0x18

    Component_140837680() { memset(this, 0, 0x18); }
    Component_140837680(Component_140837680&& tOther) noexcept
        : pOwned(tOther.pOwned), fValue(tOther.fValue), n10(tOther.n10), t14(tOther.t14)
    {
        tOther.pOwned = nullptr;
    }
    ~Component_140837680()
    {
        if (pOwned)
            sub_000000014091C340(pOwned);
    }
};

struct Vector_140837680
{
    Component_140837680* pBegin;
    Component_140837680* pEnd;
    Component_140837680* pCapacity;

    __declspec(noalias) Component_140837680* Reallocate(Component_140837680* pWhere, Component_140837680&& tValue);   // 0x000000014083AEB0
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_140590A60
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    char _unk0x10[0x28];
    Vector_140837680 tValues;               // 0x38
    Delegate_140837680* pBegin;             // 0x50
    Delegate_140837680* pEnd;               // 0x58
};

struct Registry_140590A60
{
    Pool_140590A60& Assure();   // 0x0000000140590A60
};

void sub_00000001405394F0(Pool_140590A60* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a default component for nEntity, tells the delegates and returns the component.
// 0x0000000140837680
Component_140837680* sub_0000000140837680(Registry_140590A60* pRegistry, unsigned int nEntity)
{
    Pool_140590A60* pPool = &pRegistry->Assure();
    {
        Component_140837680 tNew;
        Vector_140837680* v = &pPool->tValues;
        if (pPool->tValues.pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_140837680(static_cast<Component_140837680&&>(tNew));
            ++v->pEnd;
        }
        else
            v->Reallocate(v->pEnd, static_cast<Component_140837680&&>(tNew));
    }
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140837680* pEnd = pPool->pEnd;
    for (Delegate_140837680* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
