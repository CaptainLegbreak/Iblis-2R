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

struct Record_140C9EC40
{
    int aValues[0x144 / 4];   // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C9E9C0
{
    Record_140C9EC40* pFirst;                        // 0x00
    Record_140C9EC40* pAssign;                       // 0x08
    Record_140C9EC40* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

// Copies [pFirst, pLast) to pDest one record at a time; returns the end of the copy.
// 0x0000000140C9EC40
static __declspec(noinline) Record_140C9EC40* sub_0000000140C9EC40(const Record_140C9EC40* pFirst, const Record_140C9EC40* pLast, Record_140C9EC40* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}

struct Vector_140C9E9C0
{
    Record_140C9EC40* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline Record_140C9EC40* AtOffset(unsigned long long n) { return (Record_140C9EC40*)((char*)pData + n); }
    static __forceinline Record_140C9EC40* CopyRange(Record_140C9EC40* pFirst, Record_140C9EC40* pLast, Record_140C9EC40* pDest) { return sub_0000000140C9EC40(pFirst, pLast, pDest); }
    static __forceinline void MoveBackward(const Record_140C9EC40* pFirst, const Record_140C9EC40* pLast, Record_140C9EC40* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140C9E9C0 InsertGap(Record_140C9EC40* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x0000000140C9E9C0
Gap_140C9E9C0 Vector_140C9E9C0::InsertGap(Record_140C9EC40* pPosition, unsigned long long n)
{
    Gap_140C9E9C0 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(Record_140C9EC40);
    unsigned long long nNew = nSize + n;
    nSize = nNew;
    if (nNew <= nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(pData + (nOldSize - n), AtOffset(nOldBytes), AtOffset(nOldBytes));
            MoveBackward(pPosition, pData + (nOldSize - n), AtOffset(nOldBytes));
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyRange(pPosition, AtOffset(nOldBytes), pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = AtOffset(nOldBytes);
            tGap.pLast = pData + (nIndex + n);
        }
    }
    else
    {
        unsigned long long& nWanted = nNew;
        unsigned long long nGrown = nCapacity + nCapacity / 2;
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
        nCapacity = nCap;
        Record_140C9EC40* pNew = (Record_140C9EC40*)sub_0000000140B3AC60()->Allocate(nCap * sizeof(Record_140C9EC40), 0x10);
        Record_140C9EC40* pFirst = CopyRange(pData, pPosition, pNew);
        CopyRange(pPosition, AtOffset(nOldBytes), pFirst + n);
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
