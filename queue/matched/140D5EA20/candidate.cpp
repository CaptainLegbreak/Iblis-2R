#include <cstring>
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

struct Entry_140D5EA20
{
    float f00;                              // 0x00
    float f04;                              // 0x04

    Entry_140D5EA20() : f00(0.0f), f04(1.0f) {}
};

struct Vector_140D5EA20
{
    Entry_140D5EA20* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_140D5EA20* Begin() { return pData; }
    Entry_140D5EA20* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_140D5EA20* pFirst, Entry_140D5EA20* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_140D5EA20));
            Entry_140D5EA20* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x0000000140D5EA20
void Vector_140D5EA20::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Erase(Begin() + nNewSize, End());
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_140D5EA20* pNew = (Entry_140D5EA20*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_140D5EA20), 16);
        Entry_140D5EA20* pDest = pNew;
        for (Entry_140D5EA20 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_140D5EA20(*p);
        if (!bNotOwned)
        {
            Entry_140D5EA20* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_140D5EA20 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_140D5EA20();
    nSize = nNewSize;
}
