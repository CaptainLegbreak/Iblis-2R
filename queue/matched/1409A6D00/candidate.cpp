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
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Value_1409A6D00 { float afValue[4]; };
struct Entry_1409A6D00
{
    int nKey;                               // 0x00
    Value_1409A6D00 tValue;                 // 0x04

    Entry_1409A6D00(const Entry_1409A6D00& t) : nKey(t.nKey), tValue(t.tValue) {}
    Entry_1409A6D00& operator=(const Entry_1409A6D00& t) { nKey = t.nKey; tValue = t.tValue; return *this; }
};

struct Array_000000014088CAD0;
void* sub_000000014088CAD0(Array_000000014088CAD0* pArray, unsigned long long nMinCapacity);   // 0x000000014088CAD0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409A6D00
{
    Entry_1409A6D00* pFirst;                        // 0x00
    Entry_1409A6D00* pAssign;                       // 0x08
    Entry_1409A6D00* pLast;                         // 0x10
};

struct Vector_1409A6D00
{
    Entry_1409A6D00* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1409A6D00* CopyRange(const Entry_1409A6D00* p, const Entry_1409A6D00* pEnd, Entry_1409A6D00* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1409A6D00(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1409A6D00* pFirst, const Entry_1409A6D00* pLast, Entry_1409A6D00* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1409A6D00 InsertGap(Entry_1409A6D00* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001409A6D00
Gap_1409A6D00 Vector_1409A6D00::InsertGap(Entry_1409A6D00* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1409A6D00 tGap;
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
        Entry_1409A6D00* pNew = (Entry_1409A6D00*)sub_000000014088CAD0(reinterpret_cast<Array_000000014088CAD0*>(this), nNew);
        Entry_1409A6D00* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1409A6D00* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned && pData)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
