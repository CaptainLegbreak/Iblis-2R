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
// iblis: differs this unit's own view of the types; same registers and sizes

typedef void* Entry_14091AD50;

struct Array_000000014091ACE0;
void* sub_000000014091ACE0(Array_000000014091ACE0* pArray, unsigned long long nRequired);   // 0x000000014091ACE0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14091AD50
{
    Entry_14091AD50* pFirst;                        // 0x00
    Entry_14091AD50* pAssign;                       // 0x08
    Entry_14091AD50* pLast;                         // 0x10
};

struct Vector_14091AD50
{
    Entry_14091AD50* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_14091AD50* CopyRange(const Entry_14091AD50* p, const Entry_14091AD50* pEnd, Entry_14091AD50* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_14091AD50(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_14091AD50* pFirst, const Entry_14091AD50* pLast, Entry_14091AD50* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_14091AD50 InsertGap(Entry_14091AD50* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x000000014091AD50
Gap_14091AD50 Vector_14091AD50::InsertGap(Entry_14091AD50* pPosition, unsigned long long n)
{
    Gap_14091AD50 tGap;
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
        Entry_14091AD50* pNew = (Entry_14091AD50*)sub_000000014091ACE0(reinterpret_cast<Array_000000014091ACE0*>(this), nNew);
        Entry_14091AD50* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_14091AD50* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            if (pMemory)
                ((IAllocator_415AEB00*)&g_0000000141D0CEA0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
