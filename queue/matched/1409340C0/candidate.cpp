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

struct Value_1409340C0 { float afValue[4]; };
struct Entry_1409340C0
{
    int nKey;                               // 0x00
    Value_1409340C0 tValue;                 // 0x04

    Entry_1409340C0(const Entry_1409340C0& t) : nKey(t.nKey), tValue(t.tValue) {}
    Entry_1409340C0& operator=(const Entry_1409340C0& t) { nKey = t.nKey; tValue = t.tValue; return *this; }
};

struct Array_000000014081B6D0;
void* sub_000000014081B6D0(Array_000000014081B6D0* pArray, unsigned long long nMinCapacity);   // 0x000000014081B6D0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409340C0
{
    Entry_1409340C0* pFirst;                        // 0x00
    Entry_1409340C0* pAssign;                       // 0x08
    Entry_1409340C0* pLast;                         // 0x10
};

struct Vector_1409340C0
{
    Entry_1409340C0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1409340C0* CopyRange(const Entry_1409340C0* p, const Entry_1409340C0* pEnd, Entry_1409340C0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1409340C0(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1409340C0* pFirst, const Entry_1409340C0* pLast, Entry_1409340C0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1409340C0 InsertGap(Entry_1409340C0* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001409340C0
Gap_1409340C0 Vector_1409340C0::InsertGap(Entry_1409340C0* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1409340C0 tGap;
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
        Entry_1409340C0* pNew = (Entry_1409340C0*)sub_000000014081B6D0(reinterpret_cast<Array_000000014081B6D0*>(this), nNew);
        Entry_1409340C0* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1409340C0* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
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
