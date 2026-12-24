// iblis: std:c++17
struct Delegate_140506040
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct P8 { const void* v; P8() {} __forceinline P8(const void* x) : v(x) {} };
extern const void* g_00000001415750E0;   // 0x00000001415750E0
extern const void* const g_0000000141576E20;   // 0x0000000141576E20
struct Array_1405101F0;
void sub_00000001405101F0(Array_1405101F0* pThis, Array_1405101F0* pOther);   // 0x00000001405101F0
struct HandleArray_140510160;
void sub_0000000140510160(HandleArray_140510160* pArray);   // 0x0000000140510160

// An eight-byte id: a new one has the default value, one that was moved from or destroyed has the empty one.
struct Id_140506040
{
    P8 nValue;

    Id_140506040() : nValue(*(const P8*)&g_00000001415750E0) {}
    Id_140506040(Id_140506040&& tOther) { P8 n = (*(void const**)&g_0000000141576E20); nValue = tOther.nValue; tOther.nValue = n; } 
    void Destroy() { nValue = (*(void const**)&g_0000000141576E20); }
};

// A vector of 16-byte handles with room for one of them; the capacity's top bit marks storage it does not own.
struct Handles_140506040
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    unsigned long long aInline[2];      // 0x18

    Handles_140506040() { nSize = 0; pData = aInline; nCapacity = 0x8000000000000001; }
    Handles_140506040(Handles_140506040&& tOther) : Handles_140506040()
    {
        sub_00000001405101F0(reinterpret_cast<Array_1405101F0*>(this), reinterpret_cast<Array_1405101F0*>(&tOther));
    }
    void Destroy() { sub_0000000140510160(reinterpret_cast<HandleArray_140510160*>(this)); }
};

// The 48-byte component, default-built when added.
struct Component_140506040
{
    Id_140506040 tId;                   // 0x00
    Handles_140506040 tHandles;         // 0x08

    Component_140506040() {}
    Component_140506040(Component_140506040&& tOther) noexcept
        : tId(static_cast<Id_140506040&&>(tOther.tId)), tHandles(static_cast<Handles_140506040&&>(tOther.tHandles))
    {
    }
    // non-original: what the destructor does, called by name, so that the last store into the local isn't taken for dead.
    void Destroy()
    {
        tHandles.Destroy();
        tId.Destroy();
    }
};

struct Vector_140506040
{
    Component_140506040* pBegin;
    Component_140506040* pEnd;
    Component_140506040* pCapacity;

    Component_140506040* sub_00000001405475C0(Component_140506040* pWhere, Component_140506040&& tValue);   // 0x00000001405475C0
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_140506040
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140506040 tValues;           // 0x38
    Delegate_140506040* pBegin;         // 0x50
    Delegate_140506040* pEnd;           // 0x58
};

struct Registry_140506040
{
    Pool_140506040& Assure();   // 0x0000000140521BE0
};

void sub_00000001404CAC50(Pool_140506040* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a value-initialised component for nEntity, tells the delegates and returns the component.
// 0x0000000140506040
Component_140506040* sub_0000000140506040(Registry_140506040* pRegistry, unsigned int nEntity)
{
    Pool_140506040* pPool = &pRegistry->Assure();
    {
        Component_140506040 tNew;
        Vector_140506040* v = &pPool->tValues;
        if (v->pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_140506040(static_cast<Component_140506040&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001405475C0(v->pEnd, static_cast<Component_140506040&&>(tNew));
        tNew.Destroy();
        sub_00000001404CAC50(pPool, nEntity);
    }
    Delegate_140506040* pEnd = pPool->pEnd;
    for (Delegate_140506040* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);

    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
