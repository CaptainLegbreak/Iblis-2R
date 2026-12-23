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

struct Item_14008B140 { U64 a, b; };

struct Span_14008B140
{
    const Item_14008B140* pData;            // 0x00
    U64 nCount;                             // 0x08
};

// A small vector of 16-byte items with room for 128 in place (top bit of the capacity: storage is in place).
struct SmallVector_14008B140
{
    Item_14008B140* pData;                  // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    Item_14008B140 aLocal[128];             // 0x18
};

template<class T> inline Item_14008B140* Copy_14008B140(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}
inline void Assign_14008B140(SmallVector_14008B140* pThis, const Item_14008B140* pFirst, const Item_14008B140* pLast)
{
    U64 nCount = pLast - pFirst;
    if (!nCount)
        return;
    Item_14008B140* pDest = pThis->pData;
    if (nCount > 128)
    {
        pDest = static_cast<Item_14008B140*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Item_14008B140), 16));
        pThis->pData = pDest;
        pThis->nCapacity = nCount & 0x7fffffffffffffffull;
    }
    Copy_14008B140(pFirst, pLast, pDest);
    pThis->nSize = nCount;
}

// Constructs the small vector as a copy of the span's items, moving to heap storage past 128.
// 0x000000014008B140
void sub_000000014008B140(SmallVector_14008B140* pThis, const Span_14008B140* pSource)
{
    pThis->nSize = 0;
    pThis->pData = pThis->aLocal;
    pThis->nCapacity = 0x8000000000000080ull;
    Assign_14008B140(pThis, pSource->pData, pSource->pData + pSource->nCount);
}
