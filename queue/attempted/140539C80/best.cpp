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

struct IAlloc_140539C80;
struct IAllocVtbl_140539C80
{
    void (*pReserved0)();
    void* (*pfnAlloc)(IAlloc_140539C80* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct IAlloc_140539C80
{
    const IAllocVtbl_140539C80* pVtbl;
};

struct Element_140539C80
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    double f10;                             // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20

    Element_140539C80(Element_140539C80&& tOther)
        : p00(tOther.p00), p08(tOther.p08)
    {
        tOther.p00 = nullptr;
        tOther.p08 = nullptr;
        f10 = tOther.f10;
        n18 = tOther.n18;
        n1C = tOther.n1C;
        n20 = tOther.n20;
    }
};

struct Array_140539C80
{
    Element_140539C80* pData;               // 0x00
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

inline void Assign_140539C80(Array_140539C80* pThis, Element_140539C80* pFirst, Element_140539C80* pLast)
{
    pThis->nSize = 0;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bFixed)
    {
        IAlloc_140539C80* pAllocator = reinterpret_cast<IAlloc_140539C80*>(sub_0000000140BB4BD0());
        void* (*pfnAlloc)(IAlloc_140539C80*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        pThis->pData = (Element_140539C80*)pfnAlloc(pAllocator, nCount * sizeof(Element_140539C80), 16);
        pThis->nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_140539C80* pOut = pThis->pData;
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Element_140539C80(static_cast<Element_140539C80&&>(*pFirst));
    pThis->nSize = nCount;
}

// 0x0000000140539C80
void sub_0000000140539C80(Array_140539C80* pThis, Array_140539C80* pOther)
{
    const unsigned long long nZero = 0;
    if ((long long)pOther->nCapacityWord >= (long long)nZero)
    {
        pThis->bFixed = 0;
        pThis->pData = pOther->pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->nCapacity = 0;
        pOther->pData = (Element_140539C80*)nZero;
        pOther->nSize = nZero;
        return;
    }
    Element_140539C80* pFirst = pOther->pData;
    Assign_140539C80(pThis, pFirst, pFirst + pOther->nSize);
}
