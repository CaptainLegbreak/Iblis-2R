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

typedef unsigned int Entry_140256C20;

struct GrowArray_1400EDA80;
void* sub_00000001400EDA80(GrowArray_1400EDA80* pArray, unsigned long long nRequired);   // 0x00000001400EDA80

// Where new elements go: [pFirst, pSecond) holds old elements to assign over, [pSecond, pLast) is raw memory.
struct Gap_140256C20
{
    Entry_140256C20* pFirst;                        // 0x00
    Entry_140256C20* pSecond;                       // 0x08
    Entry_140256C20* pLast;                         // 0x10
};

struct Vector_140256C20
{
    Entry_140256C20* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_140256C20* CopyRange(const Entry_140256C20* p, const Entry_140256C20* pEnd, Entry_140256C20* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_140256C20(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_140256C20* pFirst, const Entry_140256C20* pLast, Entry_140256C20* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140256C20 InsertGap(Entry_140256C20* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x0000000140256C20
Gap_140256C20 Vector_140256C20::InsertGap(Entry_140256C20* pPosition, unsigned long long n)
{
    Gap_140256C20 tGap;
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
            tGap.pSecond = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyRange(pPosition, pData + nOldSize, pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pSecond = pData + nOldSize;
            tGap.pLast = pData + (nIndex + n);
        }
    }
    else
    {
        Entry_140256C20* pNew = (Entry_140256C20*)sub_00000001400EDA80(reinterpret_cast<GrowArray_1400EDA80*>(this), nNew);
        Entry_140256C20* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_140256C20* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pSecond = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
