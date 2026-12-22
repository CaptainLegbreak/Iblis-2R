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

struct Entry_1408C1CD0
{
    unsigned long long n00;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408C1CD0
{
    Entry_1408C1CD0* pFirst;                        // 0x00
    Entry_1408C1CD0* pAssign;                       // 0x08
    Entry_1408C1CD0* pLast;                         // 0x10
};

struct Vector_1408C1CD0
{
    Entry_1408C1CD0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1408C1CD0* End(unsigned long long n) { return pData + n; }
    static __forceinline Entry_1408C1CD0* CopyRange(const Entry_1408C1CD0* p, const Entry_1408C1CD0* pEnd, Entry_1408C1CD0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Entry_1408C1CD0(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1408C1CD0* pFirst, const Entry_1408C1CD0* pLast, Entry_1408C1CD0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1408C1CD0 InsertGap(Entry_1408C1CD0* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x00000001408C1CD0
Gap_1408C1CD0 Vector_1408C1CD0::InsertGap(Entry_1408C1CD0* pPosition, unsigned long long n)
{
    Gap_1408C1CD0 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    nSize += n;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(End(nOldSize) - n, End(nOldSize), End(nOldSize));
            MoveBackward(pPosition, End(nOldSize) - n, End(nOldSize));
            Entry_1408C1CD0* pEnd = pPosition + n;
            tGap.pFirst = pPosition;
            tGap.pAssign = pEnd;
            tGap.pLast = pEnd;
        }
        else
        {
            CopyRange(pPosition, End(nOldSize), End(nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = End(nOldSize);
            tGap.pLast = End(nIndex + n);
        }
    }
    else
    {
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        nCapacity = nNew;
        Entry_1408C1CD0* pNew = (Entry_1408C1CD0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408C1CD0), 0x10);
        Entry_1408C1CD0* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408C1CD0* pLast = pFirst + n;
        CopyRange(pPosition, End(nOldSize), pLast);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pLast;
    }
    return tGap;
}
