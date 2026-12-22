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

struct Entry_140A2CA10
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    double d10;                             // 0x10
};

struct Vector_140A2CA10
{
    Entry_140A2CA10* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_140A2CA10* Begin() { return pData; }
    Entry_140A2CA10* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_140A2CA10* pFirst, Entry_140A2CA10* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_140A2CA10));
            Entry_140A2CA10* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x0000000140A2CA10
void Vector_140A2CA10::Resize(unsigned long long nNewSize)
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
        Entry_140A2CA10* pNew = (Entry_140A2CA10*)sub_0000000140BB4BD0()->Allocate(nGrown * sizeof(Entry_140A2CA10), 16);
        Entry_140A2CA10* pDest = pNew;
        for (Entry_140A2CA10 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Entry_140A2CA10(*p);
        if (!bNotOwned)
        {
            Entry_140A2CA10* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Entry_140A2CA10 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Entry_140A2CA10();
    nSize = nNewSize;
}
