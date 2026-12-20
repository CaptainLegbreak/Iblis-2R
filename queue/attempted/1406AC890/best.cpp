// Moves an array of 32-byte elements into this one (whose storage is set up already). Heap storage the source owns
// is taken over; otherwise the elements are moved into our storage (a new block from the process allocator when
// ours is too small or not the fixed buffer).
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1406AC890
{
    void* p00;              // 0x00
    void* p08;              // 0x08
    void* p10;              // 0x10 (moved: cleared in the source)
    unsigned char b18;      // 0x18

    Element_1406AC890(Element_1406AC890&& tOther) : p00(tOther.p00), p08(tOther.p08), p10(tOther.p10), b18(0)
    {
        tOther.p10 = nullptr;
        b18 = tOther.b18;
    }
};

struct Array_1406AC890
{
    Element_1406AC890* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bFixed : 1;      //      set: pData is storage the array does not own
        };
        unsigned long long nCapacityWord;       // 0x10
    };
};

inline void Assign_1406AC890(Array_1406AC890* pThis, Element_1406AC890* pFirst, Element_1406AC890* pLast)
{
    pThis->nSize = 0;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bFixed)
    {
        pThis->pData = (Element_1406AC890*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Element_1406AC890), 0x10);
        pThis->nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_1406AC890* pOut = pThis->pData;
    for (; pFirst != pLast; ++pFirst, ++pOut)
    {
        new (pOut) Element_1406AC890(static_cast<Element_1406AC890&&>(*pFirst));
    }
    pThis->nSize = nCount;
}

// 0x00000001406AC890
void sub_00000001406AC890(Array_1406AC890* pThis, Array_1406AC890* pOther)
{
    if (!pOther->bFixed)
    {
        pThis->bFixed = 0;
        pThis->pData = pOther->pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->nCapacity = 0;
        pOther->pData = 0;
        pOther->nSize = 0;
        return;
    }
    Element_1406AC890* pFirst = pOther->pData;
    Assign_1406AC890(pThis, pFirst, pFirst + pOther->nSize);
}
