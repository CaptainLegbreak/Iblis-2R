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

// A 0x38-byte element copied as plain data.
struct Element_140533390
{
    unsigned long long aValues[7];
};

struct Vector_140533390
{
    Element_140533390* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x0000000140533390
void Vector_140533390::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Element_140533390* pNew = (Element_140533390*)pfnAlloc(pAllocator, nNew * sizeof(Element_140533390), 0x10);
        Element_140533390* pDest = pNew;
        for (Element_140533390* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Element_140533390(*p);
        if (!bNotOwned)
        {
            Element_140533390* pOld = pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
