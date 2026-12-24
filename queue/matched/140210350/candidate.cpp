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

typedef unsigned int Entry_140210350;

struct GrowArray_1400D6190;
void* sub_00000001400D6190(GrowArray_1400D6190* pArray, unsigned long long nRequired);   // 0x00000001400D6190

// Where new elements go: [pFirst, pSecond) holds old elements to assign over, [pSecond, pLast) is raw memory.
struct Gap_140210350
{
    Entry_140210350* pFirst;                        // 0x00
    Entry_140210350* pSecond;                       // 0x08
    Entry_140210350* pLast;                         // 0x10
};

struct Vector_140210350
{
    Entry_140210350* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_140210350* CopyRange(const Entry_140210350* p, const Entry_140210350* pEnd, Entry_140210350* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_140210350(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_140210350* pFirst, const Entry_140210350* pLast, Entry_140210350* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140210350 InsertGap(Entry_140210350* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x0000000140210350
Gap_140210350 Vector_140210350::InsertGap(Entry_140210350* pPosition, unsigned long long n)
{
    Gap_140210350 tGap;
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
        Entry_140210350* pNew = (Entry_140210350*)sub_00000001400D6190(reinterpret_cast<GrowArray_1400D6190*>(this), nNew);
        Entry_140210350* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_140210350* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pSecond = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
