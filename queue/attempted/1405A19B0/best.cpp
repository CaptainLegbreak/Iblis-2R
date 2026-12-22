// iblis: std:c++17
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

struct Part_1405BBB10
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08
};
struct Entry_1405BBB10
{
    int n00;   // 0x00
    Part_1405BBB10 t08;   // 0x08

    __forceinline Entry_1405BBB10() : n00(0), t08() {}

    __forceinline Entry_1405BBB10(const Entry_1405BBB10& o) : n00(o.n00), t08(o.t08) {}
    __forceinline Entry_1405BBB10& operator=(const Entry_1405BBB10& o)
    {
        n00 = o.n00;
        t08 = o.t08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1405BBB10
{
    Entry_1405BBB10* pFirst;                        // 0x00
    Entry_1405BBB10* pAssign;                       // 0x08
    Entry_1405BBB10* pLast;                         // 0x10
};

struct Vector_1405BBB10
{
    Entry_1405BBB10* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1405BBB10* CopyRange(const Entry_1405BBB10* p, const Entry_1405BBB10* pEnd, Entry_1405BBB10* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1405BBB10(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1405BBB10* pFirst, const Entry_1405BBB10* pLast, Entry_1405BBB10* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1405BBB10 InsertGap(Entry_1405BBB10* pPosition);   // 0x00000001405BBB10
    Entry_1405BBB10* sub_00000001405A19B0(const unsigned int& nKey);

    __forceinline void Grow(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nGrow = nCapacity >> 1;
            nWanted = nCapacity + (nCapacity + nGrow >= nWanted ? nGrow : 1);
            nCapacity = nWanted;
            Entry_1405BBB10* pNew = (Entry_1405BBB10*)sub_0000000140BB4BD0()->Allocate(nWanted * sizeof(Entry_1405BBB10), 0x10);
            CopyRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
};

// Finds the entry for a key in the sorted array, inserting an empty one where it belongs when there is none.
// 0x00000001405A19B0
Entry_1405BBB10* Vector_1405BBB10::sub_00000001405A19B0(const unsigned int& nKey)
{
    Entry_1405BBB10* pFirst = pData;
    Entry_1405BBB10* pEnd = pData + nSize;
    Entry_1405BBB10* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_1405BBB10* pMid = pFirst + (pLast - pFirst) / 2;
        if ((unsigned int)pMid->n00 < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst == pEnd)
    {
        if (nSize == nCapacity)
            Grow(nSize + 1);
        Entry_1405BBB10* p = new (pData + nSize) Entry_1405BBB10();
        ++nSize;
        return p;
    }
    if (nKey < (unsigned int)pFirst->n00)
    {
        const unsigned long long nIndex = pFirst - pData;
        Gap_1405BBB10 tGap = InsertGap(pFirst);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Entry_1405BBB10();
        else
            *tGap.pFirst = Entry_1405BBB10();
        return pData + nIndex;
    }
    return pFirst;
}
