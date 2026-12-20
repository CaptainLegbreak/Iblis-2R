#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 12-byte element copied member by member.
struct Element_14091FAE0
{
    int nFirst;                         // 0x00
    int nSecond;                        // 0x04
    float fValue;                       // 0x08

    struct Pair { int nB; float fC; Pair(int b, float c) : nB(b), fC(c) {} };
    Element_14091FAE0(const Element_14091FAE0& tOther) : nFirst(tOther.nFirst)
    {
        new (&nSecond) Pair(tOther.nSecond, tOther.fValue);
    }
};

struct Array_14091FAE0
{
    Element_14091FAE0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the array to hold at least nRequired elements (by half again at least).
// 0x000000014091FAE0
void sub_000000014091FAE0(Array_14091FAE0* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Element_14091FAE0* pData = (Element_14091FAE0*)pfnAlloc(pAllocator, nCapacity * sizeof(Element_14091FAE0), 0x10);
        Element_14091FAE0* pDest = pData;
        for (Element_14091FAE0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
            new (pDest) Element_14091FAE0(*p);
        if (!pArray->bNotOwned)
        {
            Element_14091FAE0* pOld = pArray->pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
