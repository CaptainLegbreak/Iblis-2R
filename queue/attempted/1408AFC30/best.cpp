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

struct Part04_1408AFC30
{
    float n04;   // 0x00
    float f08;   // 0x04
};
struct Entry_1408AFC30
{
    int n00;   // 0x00
    Part04_1408AFC30 t04;   // 0x04

    __forceinline Entry_1408AFC30(const Entry_1408AFC30& o) : n00(o.n00), t04(o.t04) {}
    __forceinline Entry_1408AFC30& operator=(const Entry_1408AFC30& o)
    {
        n00 = o.n00;
        t04 = o.t04;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408AFC30
{
    Entry_1408AFC30* pFirst;                        // 0x00
    Entry_1408AFC30* pAssign;                       // 0x08
    Entry_1408AFC30* pLast;                         // 0x10
};

struct Vector_1408AFC30
{
    Entry_1408AFC30* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1408AFC30* CopyRange(const Entry_1408AFC30* p, const Entry_1408AFC30* pEnd, Entry_1408AFC30* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1408AFC30(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1408AFC30* pFirst, const Entry_1408AFC30* pLast, Entry_1408AFC30* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1408AFC30 InsertGap(Entry_1408AFC30* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001408AFC30
Gap_1408AFC30 Vector_1408AFC30::InsertGap(Entry_1408AFC30* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1408AFC30 tGap;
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
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        nNew = nGrown >= nNew ? nGrown : nNew;
        nCapacity = nNew;
        Entry_1408AFC30* pNew = (Entry_1408AFC30*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1408AFC30), 0x10);
        Entry_1408AFC30* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408AFC30* pAfter = pFirst + n;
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
