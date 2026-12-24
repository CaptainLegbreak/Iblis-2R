// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

struct Part08_1408AF8E0
{
    unsigned long long n08;   // 0x00
    unsigned long long n10;   // 0x08
    unsigned long long n18;   // 0x10

    __forceinline Part08_1408AF8E0(const Part08_1408AF8E0& o) : n08(o.n08), n10(o.n10), n18(o.n18) {}
    __forceinline Part08_1408AF8E0& operator=(const Part08_1408AF8E0& o)
    {
        n08 = o.n08;
        n10 = o.n10;
        n18 = o.n18;
        return *this;
    }
};
struct Part20_1408AF8E0
{
    unsigned long long n20;   // 0x00
    unsigned long long n28;   // 0x08

    __forceinline Part20_1408AF8E0(const Part20_1408AF8E0& o) : n20(o.n20), n28(o.n28) {}
    __forceinline Part20_1408AF8E0& operator=(const Part20_1408AF8E0& o)
    {
        n20 = o.n20;
        n28 = o.n28;
        return *this;
    }
};
struct Entry_1408AF8E0
{
    unsigned long long n00;   // 0x00
    Part08_1408AF8E0 t08;   // 0x08
    Part20_1408AF8E0 t20;   // 0x20

    __forceinline Entry_1408AF8E0(const Entry_1408AF8E0& o) : n00(o.n00), t08(o.t08), t20(o.t20) {}
    __forceinline Entry_1408AF8E0& operator=(const Entry_1408AF8E0& o)
    {
        n00 = o.n00;
        t08 = o.t08;
        t20 = o.t20;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408AF8E0
{
    Entry_1408AF8E0* pFirst;                        // 0x00
    Entry_1408AF8E0* pAssign;                       // 0x08
    Entry_1408AF8E0* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_1408AF8E0
{
    Entry_1408AF8E0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1408AF8E0* CopyRange(const Entry_1408AF8E0* p, const Entry_1408AF8E0* pEnd, Entry_1408AF8E0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1408AF8E0(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1408AF8E0* pFirst, const Entry_1408AF8E0* pLast, Entry_1408AF8E0* pTo)
    {
        const Entry_1408AF8E0* pFrom = pLast;
        while (pFrom != pFirst)
        {
            --pFrom;
            --pTo;
            const Entry_1408AF8E0& tFrom = *pFrom;
            *pTo = tFrom;
        }
    }
    Gap_1408AF8E0 InsertGap(Entry_1408AF8E0* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001408AF8E0
Gap_1408AF8E0 Vector_1408AF8E0::InsertGap(Entry_1408AF8E0* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1408AF8E0 tGap;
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
        unsigned long long& nWanted = nNew;
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (n) pNone = 0; else pNone = (void*)(n); if (pNone) { _ReadWriteBarrier(); } }

        nCapacity = nCap;
        Entry_1408AF8E0* pNew = (Entry_1408AF8E0*)sub_0000000140B3AC60()->Allocate(nCap * sizeof(Entry_1408AF8E0), 0x10);
        Entry_1408AF8E0* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408AF8E0* pAfter = pFirst + n;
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
