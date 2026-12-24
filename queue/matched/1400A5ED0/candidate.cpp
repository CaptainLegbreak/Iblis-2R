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

typedef unsigned short Entry_1400A5ED0;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1400A5ED0
{
    Entry_1400A5ED0* pFirst;                        // 0x00
    Entry_1400A5ED0* pAssign;                       // 0x08
    Entry_1400A5ED0* pLast;                         // 0x10
};

struct Vector_1400A5ED0
{
    Entry_1400A5ED0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1400A5ED0* CopyRange(const Entry_1400A5ED0* p, const Entry_1400A5ED0* pEnd, Entry_1400A5ED0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1400A5ED0(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1400A5ED0* pFirst, const Entry_1400A5ED0* pLast, Entry_1400A5ED0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1400A5ED0 InsertGap(Entry_1400A5ED0* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x00000001400A5ED0
Gap_1400A5ED0 Vector_1400A5ED0::InsertGap(Entry_1400A5ED0* pPosition, unsigned long long n)
{
    Gap_1400A5ED0 tGap;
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
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        nNew = nGrown >= nNew ? nGrown : nNew;
        nCapacity = nNew;
        Entry_1400A5ED0* pNew = (Entry_1400A5ED0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1400A5ED0), 0x10);
        Entry_1400A5ED0* pFirst = CopyRange(pData, pPosition, pNew);
        CopyRange(pPosition, pData + nOldSize, pFirst + n);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + n;
    }
    return tGap;
}
