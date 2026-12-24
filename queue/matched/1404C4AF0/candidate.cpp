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

// A 0x38-byte element copied as plain data.
struct Element_1404C4AF0
{
    unsigned long long aValues[7];
};

struct Vector_1404C4AF0
{
    Element_1404C4AF0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x00000001404C4AF0
void Vector_1404C4AF0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Element_1404C4AF0* pNew = (Element_1404C4AF0*)pfnAlloc(pAllocator, nNew * sizeof(Element_1404C4AF0), 0x10);
        Element_1404C4AF0* pDest = pNew;
        for (Element_1404C4AF0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Element_1404C4AF0(*p);
        if (!bNotOwned)
        {
            Element_1404C4AF0* pOld = pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140B3AC60();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
