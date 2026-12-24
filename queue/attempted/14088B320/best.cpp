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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Part_14088C330
{
    long long aValue[2];   // 0x00
};
struct Entry_14088C330
{
    unsigned int n00;   // 0x00
    Part_14088C330 t04;   // 0x04

    __forceinline Entry_14088C330(unsigned int nKey, const Part_14088C330& tValue) : n00(nKey), t04(tValue) {}
    Entry_14088C330(const Entry_14088C330& o) = default;
    __forceinline Entry_14088C330(Entry_14088C330&& o) : n00(o.n00), t04(o.t04) {}
    __forceinline Entry_14088C330& operator=(const Entry_14088C330& o)
    {
        n00 = o.n00;
        t04 = o.t04;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14088C330
{
    Entry_14088C330* pFirst;                        // 0x00
    Entry_14088C330* pAssign;                       // 0x08
    Entry_14088C330* pLast;                         // 0x10
};

struct Result_14088B320
{
    Entry_14088C330* pItem;                 // 0x00
    bool bNew;                              // 0x08
};

extern const Part_14088C330 g_000000014157A260;   // 0x000000014157A260
struct Vector_14088C330
{
    Entry_14088C330* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_14088C330* CopyRange(Entry_14088C330* p, Entry_14088C330* pEnd, Entry_14088C330* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_14088C330(static_cast<Entry_14088C330&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_14088C330* pFirst, const Entry_14088C330* pLast, Entry_14088C330* pTo)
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
            Entry_14088C330* pNew = (Entry_14088C330*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14088C330), 0x10);
            Entry_14088C330* pOut = pNew;
            Entry_14088C330* pStop = pData + nSize;
            for (Entry_14088C330* p = pData; p != pStop; ++pOut, ++p)
                new (pOut) Entry_14088C330(static_cast<Entry_14088C330&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __declspec(noinline) Gap_14088C330 InsertGap(Entry_14088C330* pPosition);
    Result_14088B320 sub_000000014088B320(const unsigned int& nKey);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x000000014088C330
Gap_14088C330 Vector_14088C330::InsertGap(Entry_14088C330* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_14088C330 tGap;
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
        Entry_14088C330* pNew = (Entry_14088C330*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14088C330), 0x10);
        Entry_14088C330* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_14088C330* pAfter = pFirst + n;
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

// Adds an element to the sorted array unless its key is there; says where it is and whether it is new.
// 0x000000014088B320
Result_14088B320 Vector_14088C330::sub_000000014088B320(const unsigned int& nKey)
{
    Entry_14088C330* const pBegin = pData;
    const unsigned long long nCount = nSize;
    Entry_14088C330 tNew(nKey, g_000000014157A260);
    Entry_14088C330* const pEnd = pBegin + nCount;
    Entry_14088C330* pFirst = pBegin;
    Entry_14088C330* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_14088C330* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->n00 < tNew.n00)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    const long long nAt = pFirst - pBegin;
    Result_14088B320 tResult;
    if (pFirst == pEnd)
    {
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        // Non-original, no code: the array and its size are read again after the growth.
        _ReadWriteBarrier();
        new (pData + nSize) Entry_14088C330(tNew);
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
        const Gap_14088C330 tGap = InsertGap(pFirst);
        Entry_14088C330* const pLive = tGap.pFirst;
        Entry_14088C330* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Entry_14088C330(tNew);
        else
            *pLive = tNew;
        tResult.pItem = pData + nAt;
        tResult.bNew = true;
        return tResult;
    }
}
