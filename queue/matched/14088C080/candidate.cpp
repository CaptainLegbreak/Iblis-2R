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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Part_14088C080
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
};
struct Entry_14088C080
{
    int n00;   // 0x00
    Part_14088C080 t08;   // 0x08

    __forceinline Entry_14088C080(const Entry_14088C080& o) : n00(o.n00), t08(o.t08) {}
    __forceinline Entry_14088C080& operator=(const Entry_14088C080& o)
    {
        n00 = o.n00;
        t08 = o.t08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14088C080
{
    Entry_14088C080* pFirst;                        // 0x00
    Entry_14088C080* pAssign;                       // 0x08
    Entry_14088C080* pLast;                         // 0x10
};

struct Vector_14088C080
{
    Entry_14088C080* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_14088C080* CopyRange(const Entry_14088C080* p, const Entry_14088C080* pEnd, Entry_14088C080* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_14088C080(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_14088C080* pFirst, const Entry_14088C080* pLast, Entry_14088C080* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_14088C080 InsertGap(Entry_14088C080* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x000000014088C080
Gap_14088C080 Vector_14088C080::InsertGap(Entry_14088C080* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_14088C080 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    nSize += n;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(pData + (nOldSize - n), pData + nOldSize, pData + nOldSize);
            MoveBackward(pPosition, pData + (nOldSize - n), pData + nOldSize);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyRange(pPosition, pData + nOldSize, pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pData + nOldSize;
            tGap.pLast = pData + (nIndex + n);
        }
    }
    else
    {
        // Half as much again, or what is asked for if that is more.
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        nNew = nGrown >= nNew ? nGrown : nNew;
        nCapacity = nNew;
        Entry_14088C080* pNew = (Entry_14088C080*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14088C080), 0x10);
        Entry_14088C080* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_14088C080* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
