// iblis: std:c++17
#include <new>
using U64 = unsigned long long;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(U64 nSize, U64 nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Item_140533220 { U64 a; };

struct Span_140533220
{
    const Item_140533220* pData;            // 0x00
    U64 nCount;                             // 0x08
};

// A small vector of 8-byte items with room for 64 in place (top bit of the capacity: storage is in place).
struct SmallVector_140533220
{
    Item_140533220* pData;                  // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    Item_140533220 aLocal[64];             // 0x18
};

inline void Assign_140533220(SmallVector_140533220* pThis, const Item_140533220* pFirst, const Item_140533220* pLast)
{
    U64 nCount = pLast - pFirst;
    if (!nCount)
        return;
    Item_140533220* pDest = pThis->pData;
    if (nCount > 64)
    {
        pDest = static_cast<Item_140533220*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Item_140533220), 16));
        pThis->pData = pDest;
        pThis->nCapacity = nCount & 0x7fffffffffffffffull;
    }
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Item_140533220(*pFirst);
    pThis->nSize = nCount;
}

// Constructs the small vector as a copy of the span's items, moving to heap storage past 64.
// 0x0000000140533220
SmallVector_140533220* sub_0000000140533220(SmallVector_140533220* pThis, const Span_140533220* pSource)
{
    pThis->nSize = 0;
    pThis->pData = pThis->aLocal;
    pThis->nCapacity = 0x8000000000000040ull;
    Assign_140533220(pThis, pSource->pData, pSource->pData + pSource->nCount);
    return pThis;
}
