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

struct Entry_14025D490
{
    unsigned long long an00[0x158 / 8];     // 0x00
};

struct Vector_14025D490
{
    Entry_14025D490* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_14025D490* Begin() { return pData; }
    Entry_14025D490* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_14025D490* pFirst, Entry_14025D490* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_14025D490));
            Entry_14025D490* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x000000014025D490
void Vector_14025D490::Resize(unsigned long long nNewSize)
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
        Entry_14025D490* pNew = (Entry_14025D490*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_14025D490), 16);
        Entry_14025D490* pDest = pNew;
        for (Entry_14025D490 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Entry_14025D490(*p);
        if (!bNotOwned)
        {
            Entry_14025D490* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_14025D490 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_14025D490();
    nSize = nNewSize;
}
