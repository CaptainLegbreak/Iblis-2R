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

struct Part_140954CB0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08

    Part_140954CB0();   // 0x00000001402DCFB0
};
struct Entry_140954CB0
{
    Part_140954CB0 at00[4];                         // 0x00

    Entry_140954CB0() {}
};

struct Vector_140954CB0
{
    Entry_140954CB0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_140954CB0* Begin() { return pData; }
    Entry_140954CB0* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_140954CB0* pFirst, Entry_140954CB0* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_140954CB0));
            Entry_140954CB0* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x0000000140954CB0
void Vector_140954CB0::Resize(unsigned long long nNewSize)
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
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_140954CB0* pNew = (Entry_140954CB0*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_140954CB0), 16);
        Entry_140954CB0* pDest = pNew;
        for (Entry_140954CB0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_140954CB0(*p);
        if (!bNotOwned)
        {
            Entry_140954CB0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_140954CB0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_140954CB0();
    nSize = nNewSize;
}
