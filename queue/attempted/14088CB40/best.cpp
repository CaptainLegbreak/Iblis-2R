#include <new>
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14088CB40
{
    unsigned char nFirst;                       // 0x00
    unsigned char nSecond;                      // 0x01
    int nValue;                                 // 0x04

    Entry_14088CB40(unsigned char a, unsigned char b, const int& c) : nFirst(a), nSecond(b), nValue(c) {}
    void Set0(unsigned char a, unsigned char b, const int& c)
    {
        nFirst = a;
        nSecond = b;
        nValue = c;
    }
};

struct EntryArray_14088CB40
{
    Entry_14088CB40* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
            Entry_14088CB40* pNew = (Entry_14088CB40*)pfnAlloc(pAllocator, nNew * sizeof(Entry_14088CB40), 4);
            Entry_14088CB40* pTo = pNew;
            for (Entry_14088CB40* p = pData, *pEnd = pData + nCount; p != pEnd; ++p, ++pTo)
                *pTo = *p;
            if (!bNotOwned)
            {
                Entry_14088CB40* pOld = pData;
                IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
                pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
};

// Appends an entry built from the three values, growing the array by half when it is full.
// 0x000000014088CB40
void sub_000000014088CB40(EntryArray_14088CB40* pArray, const unsigned char& nFirst, const unsigned char& nSecond, const int& nValue)
{
    if (pArray->nCount == pArray->nCapacity)
        pArray->Grow(pArray->nCapacity + 1);
    new (pArray->pData + pArray->nCount) Entry_14088CB40(nFirst, nSecond, nValue);
    ++pArray->nCount;
}
