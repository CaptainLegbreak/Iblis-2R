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

struct Part_1408FD470
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
};
struct Entry_1408FD470
{
    unsigned int n00;   // 0x00
    Part_1408FD470 t08;   // 0x08

    __forceinline Entry_1408FD470(unsigned int nKey, const Part_1408FD470& tValue) : n00(nKey), t08(tValue) {}
    Entry_1408FD470(const Entry_1408FD470& o) = default;
    __forceinline Entry_1408FD470(Entry_1408FD470&& o) : n00(o.n00), t08(o.t08) {}
    __forceinline Entry_1408FD470& operator=(const Entry_1408FD470& o)
    {
        n00 = o.n00;
        t08 = o.t08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408FD470
{
    Entry_1408FD470* pFirst;                        // 0x00
    Entry_1408FD470* pAssign;                       // 0x08
    Entry_1408FD470* pLast;                         // 0x10
};

struct Result_1408FC970
{
    Entry_1408FD470* pItem;                 // 0x00
    bool bNew;                              // 0x08
};

struct Vector_1408FD470
{
    Entry_1408FD470* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1408FD470* CopyRange(Entry_1408FD470* p, Entry_1408FD470* pEnd, Entry_1408FD470* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1408FD470(static_cast<Entry_1408FD470&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1408FD470* pFirst, const Entry_1408FD470* pLast, Entry_1408FD470* pTo)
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
            Entry_1408FD470* pNew = (Entry_1408FD470*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408FD470), 0x10);
            Entry_1408FD470* pOut = pNew;
            Entry_1408FD470* pStop = pData + nSize;
            for (Entry_1408FD470* p = pData; p != pStop; ++pOut, ++p)
                new (pOut) Entry_1408FD470(static_cast<Entry_1408FD470&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __declspec(noinline) Gap_1408FD470 InsertGap(Entry_1408FD470* pPosition);
    Result_1408FC970 sub_00000001408FC970(const unsigned int& nKey, const Part_1408FD470& tValue);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001408FD470
Gap_1408FD470 Vector_1408FD470::InsertGap(Entry_1408FD470* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1408FD470 tGap;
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
        Entry_1408FD470* pNew = (Entry_1408FD470*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408FD470), 0x10);
        Entry_1408FD470* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408FD470* pAfter = pFirst + n;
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
// 0x00000001408FC970
Result_1408FC970 Vector_1408FD470::sub_00000001408FC970(const unsigned int& nKey, const Part_1408FD470& tValue)
{
    Entry_1408FD470* const pBegin = pData;
    const unsigned long long nCount = nSize;
    const Part_1408FD470 tCopy = tValue;
    Entry_1408FD470* pLast = pBegin + nCount;
    Entry_1408FD470* const pEnd = pBegin + nCount;
    Entry_1408FD470 tNew(nKey, tCopy);
    Entry_1408FD470* pFirst = pBegin;
    while (pFirst != pLast)
    {
        Entry_1408FD470* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->n00 < tNew.n00)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    long long nAt; nAt = pFirst - pBegin;
    Result_1408FC970 tResult;
    if (pFirst == pEnd)
    {
        if (nCount == nCapacity)
            Reserve(1 + nCapacity);
        _ReadWriteBarrier();
        new (pData + nSize) Entry_1408FD470(tNew);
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
        const Gap_1408FD470 tGap = InsertGap(pFirst);
        Entry_1408FD470* const pLive = tGap.pFirst;
        Entry_1408FD470* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Entry_1408FD470(tNew);
        else
            *pLive = tNew;
        tResult.pItem = pData + nAt;
        tResult.bNew = true;
        return tResult;
    }
}
