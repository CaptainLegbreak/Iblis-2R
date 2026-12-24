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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 20-byte element.
struct Element_14015FD90
{
    unsigned int aValues[5];
};

struct Array_14015FD90
{
    Element_14015FD90* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

static Array_14015FD90 g_0000000141D256F8;   // 0x0000000141D256F8
// iblis: differs this unit uses the type it needs of it

// Grows the global array to hold at least nRequired elements (by half again at least).
// 0x000000014015FD90
void sub_000000014015FD90(void* pUnused, unsigned long long nRequired)
{
    Array_14015FD90* pArray = &g_0000000141D256F8;
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Element_14015FD90* pData = (Element_14015FD90*)pfnAlloc(pAllocator, nCapacity * sizeof(Element_14015FD90), 0x10);
        Element_14015FD90* pDest = pData;
        for (Element_14015FD90* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
            new (pDest) Element_14015FD90(*p);
        if (!pArray->bNotOwned)
        {
            Element_14015FD90* pOld = pArray->pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140B3AC60();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
