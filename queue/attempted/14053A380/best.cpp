// Moves an array of 0x28-byte elements into this one (whose storage is set up already). Heap storage the source
// owns is taken over; otherwise the elements are move-constructed into our storage (a new block when ours is too
// small or not the fixed buffer).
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

struct IAlloc_14053A380;
struct IAllocVtbl_14053A380
{
    void (*pReserved0)();
    void* (*pfnAlloc)(IAlloc_14053A380* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct IAlloc_14053A380
{
    const IAllocVtbl_14053A380* pVtbl;
};

#pragma pack(push, 4)
struct Element_14053A380
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    double f10;                             // 0x10
    int n18;                                // 0x18
    long long n1C;                          // 0x1C (unaligned: packed)
    int n24;                                // 0x24

    Element_14053A380(Element_14053A380&& tOther)
        : p00(tOther.p00), p08(tOther.p08)
    {
        tOther.p00 = nullptr;
        tOther.p08 = nullptr;
        f10 = tOther.f10;
        n18 = tOther.n18;
        n1C = tOther.n1C;
        n24 = tOther.n24;
    }
};
#pragma pack(pop)

struct Array_14053A380
{
    Element_14053A380* pData;               // 0x00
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

inline void Assign_14053A380(Array_14053A380* pThis, Element_14053A380* pFirst, Element_14053A380* pLast)
{
    pThis->nSize = 0;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bFixed)
    {
        IAlloc_14053A380* pAllocator = reinterpret_cast<IAlloc_14053A380*>(sub_0000000140BB4BD0());
        void* (*pfnAlloc)(IAlloc_14053A380*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        pThis->pData = (Element_14053A380*)pfnAlloc(pAllocator, nCount * sizeof(Element_14053A380), 16);
        pThis->nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_14053A380* pOut = pThis->pData;
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Element_14053A380(static_cast<Element_14053A380&&>(*pFirst));
    pThis->nSize = nCount;
}

// 0x000000014053A380
void sub_000000014053A380(Array_14053A380* pThis, Array_14053A380* pOther)
{
    if (!pOther->bFixed)
    {
        pThis->bFixed = 0;
        pThis->pData = pOther->pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->nCapacity = 0;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        return;
    }
    Element_14053A380* pFirst = pOther->pData;
    Assign_14053A380(pThis, pFirst, pFirst + pOther->nSize);
}
