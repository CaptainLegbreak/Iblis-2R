// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Part_1408FD720
{
    long long aValue[2];   // 0x00
};
struct Entry_1408FD720
{
    unsigned int n00;   // 0x00
    Part_1408FD720 t04;   // 0x04

    __forceinline Entry_1408FD720(unsigned int nKey, const Part_1408FD720& tValue) : n00(nKey), t04(tValue) {}
    Entry_1408FD720(const Entry_1408FD720& o) = default;
    __forceinline Entry_1408FD720(Entry_1408FD720&& o) : n00(o.n00), t04(o.t04) {}
    __forceinline Entry_1408FD720& operator=(const Entry_1408FD720& o)
    {
        n00 = o.n00;
        t04 = o.t04;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408FD720
{
    Entry_1408FD720* pFirst;                        // 0x00
    Entry_1408FD720* pAssign;                       // 0x08
    Entry_1408FD720* pLast;                         // 0x10
};

struct Result_1408FC710
{
    Entry_1408FD720* pItem;                 // 0x00
    bool bNew;                              // 0x08
};

extern const Part_1408FD720 g_000000014165C000;   // 0x000000014165C000
struct Vector_1408FD720
{
    Entry_1408FD720* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1408FD720* CopyRange(Entry_1408FD720* p, Entry_1408FD720* pEnd, Entry_1408FD720* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1408FD720(static_cast<Entry_1408FD720&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1408FD720* pFirst, const Entry_1408FD720* pLast, Entry_1408FD720* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1408FD720* pNew = (Entry_1408FD720*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408FD720), 0x10);
            Entry_1408FD720* pOut = pNew;
            Entry_1408FD720* pStop = pData + nSize;
            for (Entry_1408FD720* p = pData; p != pStop; ++pOut, ++p)
                new (pOut) Entry_1408FD720(static_cast<Entry_1408FD720&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __declspec(noinline) Gap_1408FD720 InsertGap(Entry_1408FD720* pPosition);
    Result_1408FC710 sub_00000001408FC710(const unsigned int& nKey);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001408FD720
Gap_1408FD720 Vector_1408FD720::InsertGap(Entry_1408FD720* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1408FD720 tGap;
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
        Entry_1408FD720* pNew = (Entry_1408FD720*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408FD720), 0x10);
        Entry_1408FD720* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408FD720* pAfter = pFirst + n;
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

// Adds an element to the sorted array unless its key is there; says where it is and whether it is new.
// 0x00000001408FC710
Result_1408FC710 Vector_1408FD720::sub_00000001408FC710(const unsigned int& nKey)
{
    Entry_1408FD720* const pBegin = pData;
    const unsigned long long nCount = nSize;
    Entry_1408FD720 tNew(nKey, g_000000014165C000);
    Entry_1408FD720* const pEnd = pBegin + nCount;
    Entry_1408FD720* pFirst = pBegin;
    Entry_1408FD720* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_1408FD720* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->n00 < tNew.n00)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    const long long nAt = pFirst - pBegin;
    Result_1408FC710 tResult;
    if (pFirst == pEnd)
    {
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        // Non-original, no code: the array and its size are read again after the growth.
        _ReadWriteBarrier();
        new (pData + nSize) Entry_1408FD720(tNew);
        ++nSize;
        tResult.pItem = pData + nAt;
        tResult.bNew = true;
        return tResult;
    }
    else if (!(tNew.n00 < pFirst->n00))
    {
        tResult.pItem = pFirst;
        tResult.bNew = false;
        return tResult;
    }
    else
    {
        const Gap_1408FD720 tGap = InsertGap(pFirst);
        Entry_1408FD720* const pLive = tGap.pFirst;
        Entry_1408FD720* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Entry_1408FD720(tNew);
        else
            *pLive = tNew;
        tResult.pItem = pData + nAt;
        tResult.bNew = true;
        return tResult;
    }
}
