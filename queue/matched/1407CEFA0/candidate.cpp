// iblis: std:c++17
#include <new>
static __forceinline unsigned long long One() { return 1; }
struct N { unsigned long long v; };

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* Entry_1407CEFA0;

struct Array_14051DA60;
void* sub_000000014051DA60(Array_14051DA60* pArray, unsigned long long nMinCapacity);   // 0x000000014051DA60

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1407CEFA0
{
    Entry_1407CEFA0* pFirst;                        // 0x00
    Entry_1407CEFA0* pAssign;                       // 0x08
    Entry_1407CEFA0* pLast;                         // 0x10
};

struct Vector_1407CEFA0
{
    Entry_1407CEFA0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1407CEFA0* CopyRange(const Entry_1407CEFA0* p, const Entry_1407CEFA0* pEnd, Entry_1407CEFA0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1407CEFA0(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1407CEFA0* pFirst, const Entry_1407CEFA0* pLast, Entry_1407CEFA0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1407CEFA0 InsertGap(Entry_1407CEFA0* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001407CEFA0
Gap_1407CEFA0 Vector_1407CEFA0::InsertGap(Entry_1407CEFA0* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1407CEFA0 tGap;
    unsigned long long nOldSize = nSize;
    unsigned long long nIndex = pPosition - pData;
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
        Entry_1407CEFA0* pNew = (Entry_1407CEFA0*)sub_000000014051DA60(reinterpret_cast<Array_14051DA60*>(this), nNew);
        Entry_1407CEFA0* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1407CEFA0* pAfter = pFirst + n;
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
