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

typedef void* Entry_1408A9740;

struct Array_00000001408A96D0;
void* sub_00000001408A96D0(Array_00000001408A96D0* pArray, unsigned long long nRequired);   // 0x00000001408A96D0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408A9740
{
    Entry_1408A9740* pFirst;                        // 0x00
    Entry_1408A9740* pAssign;                       // 0x08
    Entry_1408A9740* pLast;                         // 0x10
};

struct Vector_1408A9740
{
    Entry_1408A9740* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1408A9740* CopyRange(const Entry_1408A9740* p, const Entry_1408A9740* pEnd, Entry_1408A9740* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1408A9740(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1408A9740* pFirst, const Entry_1408A9740* pLast, Entry_1408A9740* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1408A9740 InsertGap(Entry_1408A9740* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x00000001408A9740
Gap_1408A9740 Vector_1408A9740::InsertGap(Entry_1408A9740* pPosition, unsigned long long n)
{
    Gap_1408A9740 tGap;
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
        Entry_1408A9740* pNew = (Entry_1408A9740*)sub_00000001408A96D0(reinterpret_cast<Array_00000001408A96D0*>(this), nNew);
        Entry_1408A9740* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408A9740* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            if (pMemory)
                ((IAllocator_415AEB00*)&g_0000000141C1DCD0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
