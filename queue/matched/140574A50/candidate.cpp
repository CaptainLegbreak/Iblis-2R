// iblis: std:c++17
struct Delegate_140574A50
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct P8 { const void* v; P8() {} __forceinline P8(const void* x) : v(x) {} };
extern const void* g_0000000141650E58;   // 0x0000000141650E58
extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0
struct Array_14057EC00;
void sub_000000014057EC00(Array_14057EC00* pThis, Array_14057EC00* pOther);   // 0x000000014057EC00
struct HandleArray_14057EB70;
void sub_000000014057EB70(HandleArray_14057EB70* pArray);   // 0x000000014057EB70

// An eight-byte id: a new one has the default value, one that was moved from or destroyed has the empty one.
struct Id_140574A50
{
    P8 nValue;

    Id_140574A50() : nValue(*(const P8*)&g_0000000141650E58) {}
    Id_140574A50(Id_140574A50&& tOther) { P8 n = (*(void const**)&g_0000000141658BC0); nValue = tOther.nValue; tOther.nValue = n; } 
    void Destroy() { nValue = (*(void const**)&g_0000000141658BC0); }
};

// A vector of 16-byte handles with room for one of them; the capacity's top bit marks storage it does not own.
struct Handles_140574A50
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    unsigned long long aInline[2];      // 0x18

    Handles_140574A50() { nSize = 0; pData = aInline; nCapacity = 0x8000000000000001; }
    Handles_140574A50(Handles_140574A50&& tOther) : Handles_140574A50()
    {
        sub_000000014057EC00(reinterpret_cast<Array_14057EC00*>(this), reinterpret_cast<Array_14057EC00*>(&tOther));
    }
    void Destroy() { sub_000000014057EB70(reinterpret_cast<HandleArray_14057EB70*>(this)); }
};

// The 48-byte component, default-built when added.
struct Component_140574A50
{
    Id_140574A50 tId;                   // 0x00
    Handles_140574A50 tHandles;         // 0x08

    Component_140574A50() {}
    Component_140574A50(Component_140574A50&& tOther) noexcept
        : tId(static_cast<Id_140574A50&&>(tOther.tId)), tHandles(static_cast<Handles_140574A50&&>(tOther.tHandles))
    {
    }
    // non-original: what the destructor does, called by name, so that the last store into the local isn't taken for dead.
    void Destroy()
    {
        tHandles.Destroy();
        tId.Destroy();
    }
};

struct Vector_140574A50
{
    Component_140574A50* pBegin;
    Component_140574A50* pEnd;
    Component_140574A50* pCapacity;

    Component_140574A50* sub_00000001405B6090(Component_140574A50* pWhere, Component_140574A50&& tValue);   // 0x00000001405B6090
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_140574A50
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140574A50 tValues;           // 0x38
    Delegate_140574A50* pBegin;         // 0x50
    Delegate_140574A50* pEnd;           // 0x58
};

struct Registry_140574A50
{
    Pool_140574A50& Assure();   // 0x00000001405905B0
};

void sub_00000001405394F0(Pool_140574A50* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds a value-initialised component for nEntity, tells the delegates and returns the component.
// 0x0000000140574A50
Component_140574A50* sub_0000000140574A50(Registry_140574A50* pRegistry, unsigned int nEntity)
{
    Pool_140574A50* pPool = &pRegistry->Assure();
    {
        Component_140574A50 tNew;
        Vector_140574A50* v = &pPool->tValues;
        if (v->pEnd != pPool->tValues.pCapacity)
        {
            ::new ((void*)v->pEnd) Component_140574A50(static_cast<Component_140574A50&&>(tNew));
            ++v->pEnd;
        }
        else
            v->sub_00000001405B6090(v->pEnd, static_cast<Component_140574A50&&>(tNew));
        tNew.Destroy();
        sub_00000001405394F0(pPool, nEntity);
    }
    Delegate_140574A50* pEnd = pPool->pEnd;
    for (Delegate_140574A50* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);

    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
