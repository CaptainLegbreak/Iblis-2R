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
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_1408846E0;
void sub_00000001408846E0(Element_1408846E0* pFirst, Element_1408846E0* pLast);   // 0x00000001408846E0

struct Element_1408A7440
{
    char aData[0x50];
};

struct Inner_1408A7440
{
    Element_1408A7440* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set: not owned

    void MoveFrom(Inner_1408A7440& tOther);   // 0x00000001408A7BE0
    Inner_1408A7440(Inner_1408A7440&& tOther) : pData(nullptr), nSize(0), nCapacity(0) { MoveFrom(tOther); }
    Inner_1408A7440& operator=(Inner_1408A7440&& tOther)
    {
        if (this != &tOther)
        {
            Destroy();
            MoveFrom(tOther);
        }
        return *this;
    }
    __forceinline void Destroy()
    {
        sub_00000001408846E0(reinterpret_cast<Element_1408846E0*>(pData), reinterpret_cast<Element_1408846E0*>(pData + nSize));
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
    ~Inner_1408A7440()
    {
        sub_00000001408846E0(reinterpret_cast<Element_1408846E0*>(pData), reinterpret_cast<Element_1408846E0*>(pData + nSize));
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Entry_1408A7440
{
    unsigned long long nKey;                // 0x00
    Inner_1408A7440 tValue;                 // 0x08

    Entry_1408A7440(Entry_1408A7440&& tOther) : tValue(static_cast<Inner_1408A7440&&>(tOther.tValue)), nKey(tOther.nKey) {} 
    Entry_1408A7440& operator=(Entry_1408A7440&& tOther)
    {
        nKey = tOther.nKey;
        tValue = static_cast<Inner_1408A7440&&>(tOther.tValue);
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408A7440
{
    Entry_1408A7440* pFirst;                        // 0x00
    Entry_1408A7440* pAssign;                       // 0x08
    Entry_1408A7440* pLast;                         // 0x10
};

struct Vector_1408A7440
{
    Entry_1408A7440* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes)
    {
        return !nBytes ? nullptr : reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Allocate(nBytes, 8);
    }
    static __forceinline Entry_1408A7440* CopyRange(Entry_1408A7440* p, Entry_1408A7440* pEnd, Entry_1408A7440* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
        {
            Entry_1408A7440& tFrom = *p;
            new (pTo) Entry_1408A7440(static_cast<Entry_1408A7440&&>(tFrom));
        }
        return pTo;
    }
    // The same with the range by reference, as the move past the end takes it.
    static __forceinline Entry_1408A7440* CopyTail(Entry_1408A7440* const& pFirst, Entry_1408A7440* const& pEnd, Entry_1408A7440* const& pInto)
    {
        Entry_1408A7440* pTo = pInto;
        for (Entry_1408A7440* p = pFirst; p != pEnd; ++pTo, ++p)
        {
            Entry_1408A7440& tFrom = *p;
            new (pTo) Entry_1408A7440(static_cast<Entry_1408A7440&&>(tFrom));
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Entry_1408A7440* pFirst, Entry_1408A7440* pLast, Entry_1408A7440* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Entry_1408A7440&&>(*--pLast);
    }
    Gap_1408A7440 InsertGap(Entry_1408A7440* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x00000001408A7440
Gap_1408A7440 Vector_1408A7440::InsertGap(Entry_1408A7440* pPosition, unsigned long long n)
{
    n = 1;                                          // every caller passes 1: LTCG made the count a constant
    Gap_1408A7440 tGap;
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
            CopyTail(pPosition, pData + nOldSize, pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pData + nOldSize;
            tGap.pLast = pData + (nIndex + n);
        }
    }
    else
    {
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        nCapacity = nNew;
        Entry_1408A7440* pNew = (Entry_1408A7440*)Allocate(nNew * sizeof(Entry_1408A7440));
        Entry_1408A7440* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408A7440* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        for (Entry_1408A7440 *p = pData, *pEnd = pData + nOldSize; p != pEnd; ++p)
            p->~Entry_1408A7440();
        if (!bNotOwned && pData)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
