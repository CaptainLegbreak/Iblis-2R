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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* Entry_14075E060;

struct Array_1404AF730;
void* sub_00000001404AF730(Array_1404AF730* pArray, unsigned long long nMinCapacity);   // 0x00000001404AF730

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14075E060
{
    Entry_14075E060* pFirst;                        // 0x00
    Entry_14075E060* pAssign;                       // 0x08
    Entry_14075E060* pLast;                         // 0x10
};

struct Vector_14075E060
{
    Entry_14075E060* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_14075E060* CopyRange(const Entry_14075E060* p, const Entry_14075E060* pEnd, Entry_14075E060* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_14075E060(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_14075E060* pFirst, const Entry_14075E060* pLast, Entry_14075E060* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_14075E060 InsertGap(Entry_14075E060* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x000000014075E060
Gap_14075E060 Vector_14075E060::InsertGap(Entry_14075E060* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_14075E060 tGap;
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
        Entry_14075E060* pNew = (Entry_14075E060*)sub_00000001404AF730(reinterpret_cast<Array_1404AF730*>(this), nNew);
        Entry_14075E060* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_14075E060* pAfter = pFirst + n;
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
