// 0x00000001404E7C70  add an entity's 0xD0-byte component (default value) to its pool and tell the delegates
#include <new>
struct Delegate_1404E7C70
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Element_1404E7C70
{
    char aData[0x10];
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma function(memset)

// A vector with room for 8 elements inside it; the top bit of the capacity marks the inline storage.
struct SmallVector_1404E7C70
{
    Element_1404E7C70* pBegin;          // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    Element_1404E7C70 aInline[8];       // 0x18
};

struct Component_1404E7C70
{
    unsigned int nEntity;               // 0x00
    char _unk0x04[0x10];
    int n14;                            // 0x14
    char _unk0x18[0x8];
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    SmallVector_1404E7C70 tItems;       // 0x38

    Component_1404E7C70()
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

struct ComponentVector_1404E7C70
{
    Component_1404E7C70* pBegin;
    Component_1404E7C70* pEnd;
    Component_1404E7C70* pCapacity;
};

// Paged sparse set of entities with one component per entity, and the delegates told when one is added.
struct Pool_1404E7C70
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    ComponentVector_1404E7C70 tValues;  // 0x38
    Delegate_1404E7C70* pBegin;         // 0x50
    Delegate_1404E7C70* pEnd;           // 0x58
};

void sub_000000014053EE30(ComponentVector_1404E7C70* pVector, Component_1404E7C70* pWhere);   // 0x000000014053EE30
void sub_00000001404CAC50(Pool_1404E7C70* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

inline void EmplaceBack_1404E7C70(ComponentVector_1404E7C70& tVector)
{
    Component_1404E7C70* pEnd = tVector.pEnd;
    if (pEnd != tVector.pCapacity)
    {
        ::new (static_cast<void*>(pEnd)) Component_1404E7C70();
        tVector.pEnd += 1;
    }
    else
        sub_000000014053EE30(&tVector, pEnd);
}

// Adds nEntity with a default component, tells the delegates and returns the new component.
// 0x00000001404E7C70
Component_1404E7C70* sub_00000001404E7C70(Pool_1404E7C70* pPool, void* pRegistry, unsigned int nEntity)
{
    EmplaceBack_1404E7C70(pPool->tValues);
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_1404E7C70* pEnd = pPool->pEnd;
    for (Delegate_1404E7C70* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
