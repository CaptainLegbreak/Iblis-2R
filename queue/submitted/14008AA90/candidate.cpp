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

struct Entry_14008AA90
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14008AA90
{
    Entry_14008AA90* pFirst;                        // 0x00
    Entry_14008AA90* pAssign;                       // 0x08
    Entry_14008AA90* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_14008AA90
{
    Entry_14008AA90* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_14008AA90* CopyRange(const Entry_14008AA90* p, const Entry_14008AA90* pEnd, Entry_14008AA90* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_14008AA90(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_14008AA90* pFirst, const Entry_14008AA90* pLast, Entry_14008AA90* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_14008AA90 InsertGap(Entry_14008AA90* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x000000014008AA90
Gap_14008AA90 Vector_14008AA90::InsertGap(Entry_14008AA90* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_14008AA90 tGap;
    unsigned long long nOldSize = nSize;
    unsigned long long nIndex = pPosition - pData;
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
        unsigned long long& nWanted = nNew;
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
        nCapacity = nCap;
        Entry_14008AA90* pNew = (Entry_14008AA90*)sub_0000000140BB4BD0()->Allocate(nCap * sizeof(Entry_14008AA90), 0x10);
        Entry_14008AA90* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_14008AA90* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
