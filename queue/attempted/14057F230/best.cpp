#include <new>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocFn_14057F230)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);

// The allocation slot is read into a register before the call, which a plain virtual call does not give.
inline void* MEMORY_Alloc_14057F230(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_14057F230 pfnAlloc = (*reinterpret_cast<AllocFn_14057F230**>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

// The move constructor is defined here so the loop below can keep its pointers in registers across the call, as
// the whole-program build did.
namespace
{
struct OwnedPtr_1405B7340
{
    void* p;

    OwnedPtr_1405B7340(OwnedPtr_1405B7340&& tOther) : p(tOther.p)
    {
        tOther.p = nullptr;
    }
};

struct Pair_1405B7340
{
    float x;
    float y;
};

struct Part_1405B7340
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    Pair_1405B7340 t10;                 // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    void* p40;                          // 0x40
    OwnedPtr_1405B7340 tOwned;          // 0x48
};

struct Block_1405B7340
{
    float a[4];
};

struct Object_1405B7340
{
    int n00;                            // 0x00
    Part_1405B7340 tFirst;              // 0x08
    Part_1405B7340 tSecond;             // 0x58
    Block_1405B7340 tBlock;             // 0xA8
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC

    __declspec(noinline) Object_1405B7340(Object_1405B7340&& tOther);
};

// 0x00000001405B7340
Object_1405B7340::Object_1405B7340(Object_1405B7340&& tOther) = default;
}

struct Array_14057F230
{
    Object_1405B7340* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Moves [pBegin, pEnd) into the array, which is empty: new storage unless ours is borrowed and big enough.
inline void ARRAY_Assign_14057F230(Array_14057F230* pThis, Object_1405B7340* pBegin, Object_1405B7340* pEnd)
{
    unsigned long long nCount = pEnd - pBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Object_1405B7340*)MEMORY_Alloc_14057F230(nCount * sizeof(Object_1405B7340));
        pThis->nCapacity = nCount;
        pThis->bNotOwned = 0;
    }
    Object_1405B7340* pDest = pThis->pData;
    for (Object_1405B7340* p = pBegin; p != pEnd; ++pDest, ++p)
        new (pDest) Object_1405B7340(std::move(*p));
    pThis->nSize = nCount;
}

// Takes pOther's entries: its storage when that is pOther's own, otherwise moves each entry across, into new storage
// unless ours is borrowed and big enough.
// 0x000000014057F230
void sub_000000014057F230(Array_14057F230* pThis, Array_14057F230* pOther)
{
    if (!pOther->bNotOwned)
    {
        Object_1405B7340* pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->pData = pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }

    pThis->nSize = 0;
    ARRAY_Assign_14057F230(pThis, pOther->pData, pOther->pData + pOther->nSize);
}
