// 0x0000000140556510  add an entity's 0xD0-byte component (default value) to its pool and tell the delegates
#include <new>
struct Delegate_140556510
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Element_140556510
{
    char aData[0x10];
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma function(memset)

// A vector with room for 8 elements inside it; the top bit of the capacity marks the inline storage.
struct SmallVector_140556510
{
    Element_140556510* pBegin;          // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    Element_140556510 aInline[8];       // 0x18
};

struct Component_140556510
{
    unsigned int nEntity;               // 0x00
    char _unk0x04[0x10];
    int n14;                            // 0x14
    char _unk0x18[0x8];
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    SmallVector_140556510 tItems;       // 0x38

    Component_140556510()
    {
        memset(this, 0, sizeof(*this));
        nEntity = 0xFFFFF;
        n14 = 0;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        tItems.nSize = 0;
        tItems.pBegin = tItems.aInline;
        tItems.nCapacity = 0x8000000000000008ull;
    }
};

struct ComponentVector_140556510
{
    Component_140556510* pBegin;
    Component_140556510* pEnd;
    Component_140556510* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_140556510
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    ComponentVector_140556510 tValues;  // 0x38
    Delegate_140556510* pBegin;         // 0x50
    Delegate_140556510* pEnd;           // 0x58
};

void sub_00000001405AD760(ComponentVector_140556510* pVector, Component_140556510* pWhere);   // 0x00000001405AD760
void sub_00000001405394F0(Pool_140556510* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

inline void EmplaceBack_140556510(ComponentVector_140556510& tVector)
{
    Component_140556510* pEnd = tVector.pEnd;
    if (pEnd != tVector.pCapacity)
    {
        ::new (static_cast<void*>(pEnd)) Component_140556510();
        tVector.pEnd += 1;
    }
    else
        sub_00000001405AD760(&tVector, pEnd);
}

// Adds nEntity with a default component, tells the delegates and returns the new component.
// 0x0000000140556510
Component_140556510* sub_0000000140556510(Pool_140556510* pPool, void* pRegistry, unsigned int nEntity)
{
    EmplaceBack_140556510(pPool->tValues);
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140556510* pEnd = pPool->pEnd;
    for (Delegate_140556510* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
