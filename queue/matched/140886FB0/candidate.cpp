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

struct Member38_14050F630;
Member38_14050F630* sub_0000000140510D30(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510D30
struct Member38_14050F630
{
    unsigned long long aData[11];

    __forceinline Member38_14050F630& operator=(Member38_14050F630&& tOther) { return *sub_0000000140510D30(this, &tOther); }
};
struct Entry_140886F30
{
    int nKey;                               // 0x00
    Member38_14050F630 tValue;                       // 0x08
};
Entry_140886F30* sub_00000001408871C0(const Entry_140886F30* pFirst, const Entry_140886F30* pLast, Entry_140886F30* pDest);   // 0x00000001408871C0
void sub_0000000140886F30(Entry_140886F30* pFirst, Entry_140886F30* pLast);   // 0x0000000140886F30

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140886FB0
{
    Entry_140886F30* pFirst;                        // 0x00
    Entry_140886F30* pAssign;                       // 0x08
    Entry_140886F30* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_140886FB0
{
    Entry_140886F30* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline Entry_140886F30* AtOffset(unsigned long long n) { return (Entry_140886F30*)((char*)pData + n); }
    static __forceinline Entry_140886F30* CopyRange(Entry_140886F30* p, Entry_140886F30* pEnd, Entry_140886F30* pTo)
    {
        return sub_00000001408871C0(p, pEnd, pTo);
    }
    static __forceinline void MoveBackward(Entry_140886F30* pFirst, Entry_140886F30* pLast, Entry_140886F30* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Entry_140886F30&&>(*--pLast);
    }
    Gap_140886FB0 InsertGap(Entry_140886F30* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x0000000140886FB0
Gap_140886FB0 Vector_140886FB0::InsertGap(Entry_140886F30* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_140886FB0 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(Entry_140886F30);
    nSize += n;
    unsigned long long nNew = nSize;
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
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
        nCapacity = nCap;
        Entry_140886F30* pNew = (Entry_140886F30*)sub_0000000140B3AC60()->Allocate(nCap * sizeof(Entry_140886F30), 0x10);
        Entry_140886F30* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_140886F30* pAfter = pFirst + n;
        CopyRange(pPosition, AtOffset(nOldBytes), pAfter);
        sub_0000000140886F30(pData, AtOffset(nOldBytes));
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
