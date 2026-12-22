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

struct Entry_1409BAFF0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int n08;                                // 0x08
};

struct Vector_1409BAFF0
{
    Entry_1409BAFF0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_1409BAFF0* Begin() { return pData; }
    Entry_1409BAFF0* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_1409BAFF0* pFirst, Entry_1409BAFF0* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_1409BAFF0));
            Entry_1409BAFF0* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x00000001409BAFF0
void Vector_1409BAFF0::Resize(unsigned long long nNewSize)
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
        Entry_1409BAFF0* pNew = (Entry_1409BAFF0*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_1409BAFF0), 16);
        Entry_1409BAFF0* pDest = pNew;
        for (Entry_1409BAFF0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_1409BAFF0(*p);
        if (!bNotOwned)
        {
            Entry_1409BAFF0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    nSize = nNewSize;
}
