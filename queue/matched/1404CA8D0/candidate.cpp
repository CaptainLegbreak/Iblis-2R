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

struct Entry_1404CA8D0
{
    unsigned long long n00;   // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404CA8D0
{
    Entry_1404CA8D0* pFirst;                        // 0x00
    Entry_1404CA8D0* pAssign;                       // 0x08
    Entry_1404CA8D0* pLast;                         // 0x10
};

struct Vector_1404CA8D0
{
    Entry_1404CA8D0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1404CA8D0* CopyRange(const Entry_1404CA8D0* p, const Entry_1404CA8D0* pEnd, Entry_1404CA8D0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1404CA8D0(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1404CA8D0* pFirst, const Entry_1404CA8D0* pLast, Entry_1404CA8D0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1404CA8D0 InsertGap(Entry_1404CA8D0* pPosition);
};

extern Vector_1404CA8D0 g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the same object seen through this vector element

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001404CA8D0
Gap_1404CA8D0 Vector_1404CA8D0::InsertGap(Entry_1404CA8D0* pPosition)
{
    Vector_1404CA8D0* pThis = &g_0000000141E15818;
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1404CA8D0 tGap;
    unsigned long long nIndex = pPosition - pThis->pData;
    unsigned long long nOldSize = pThis->nSize;
    pThis->nSize += n;
    unsigned long long nNew = pThis->nSize;
    if (nNew <= pThis->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(pThis->pData + (nOldSize - n), pThis->pData + nOldSize, pThis->pData + nOldSize);
            MoveBackward(pPosition, pThis->pData + (nOldSize - n), pThis->pData + nOldSize);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyRange(pPosition, pThis->pData + nOldSize, pThis->pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pThis->pData + nOldSize;
            tGap.pLast = pThis->pData + (nIndex + n);
        }
    }
    else
    {
        // Half as much again, or what is asked for if that is more.
        unsigned long long nGrown = pThis->nCapacity + (pThis->nCapacity >> 1);
        nNew = nGrown >= nNew ? nGrown : nNew;
        pThis->nCapacity = nNew;
        Entry_1404CA8D0* pNew = (Entry_1404CA8D0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1404CA8D0), 0x10);
        Entry_1404CA8D0* pFirst = CopyRange(pThis->pData, pPosition, pNew);
        CopyRange(pPosition, pThis->pData + nOldSize, pFirst + n);
        if (!pThis->bNotOwned)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + n;
    }
    return tGap;
}
