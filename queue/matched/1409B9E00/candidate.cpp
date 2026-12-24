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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1409B9E00
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    double d10;                             // 0x10
};

struct Vector_1409B9E00
{
    Entry_1409B9E00* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_1409B9E00* Begin() { return pData; }
    Entry_1409B9E00* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_1409B9E00* pFirst, Entry_1409B9E00* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_1409B9E00));
            Entry_1409B9E00* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x00000001409B9E00
void Vector_1409B9E00::Resize(unsigned long long nNewSize)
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
        Entry_1409B9E00* pNew = (Entry_1409B9E00*)sub_0000000140B3AC60()->Allocate(nGrown * sizeof(Entry_1409B9E00), 16);
        Entry_1409B9E00* pDest = pNew;
        for (Entry_1409B9E00 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_1409B9E00(*p);
        if (!bNotOwned)
        {
            Entry_1409B9E00* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_1409B9E00 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_1409B9E00();
    nSize = nNewSize;
}
