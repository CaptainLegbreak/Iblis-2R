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

struct Member38_14057E040;
Member38_14057E040* sub_000000014057F740(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057F740
struct Member38_14057E040
{
    unsigned long long aData[11];

    __forceinline Member38_14057E040& operator=(Member38_14057E040&& tOther) { return *sub_000000014057F740(this, &tOther); }
};
struct Entry_1408F8320
{
    int nKey;                               // 0x00
    Member38_14057E040 tValue;                       // 0x08
};
Entry_1408F8320* sub_00000001408F85B0(const Entry_1408F8320* pFirst, const Entry_1408F8320* pLast, Entry_1408F8320* pDest);   // 0x00000001408F85B0
void sub_00000001408F8320(Entry_1408F8320* pFirst, Entry_1408F8320* pLast);   // 0x00000001408F8320

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408F83A0
{
    Entry_1408F8320* pFirst;                        // 0x00
    Entry_1408F8320* pAssign;                       // 0x08
    Entry_1408F8320* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_1408F83A0
{
    Entry_1408F8320* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline Entry_1408F8320* AtOffset(unsigned long long n) { return (Entry_1408F8320*)((char*)pData + n); }
    static __forceinline Entry_1408F8320* CopyRange(Entry_1408F8320* p, Entry_1408F8320* pEnd, Entry_1408F8320* pTo)
    {
        return sub_00000001408F85B0(p, pEnd, pTo);
    }
    static __forceinline void MoveBackward(Entry_1408F8320* pFirst, Entry_1408F8320* pLast, Entry_1408F8320* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Entry_1408F8320&&>(*--pLast);
    }
    Gap_1408F83A0 InsertGap(Entry_1408F8320* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001408F83A0
Gap_1408F83A0 Vector_1408F83A0::InsertGap(Entry_1408F8320* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1408F83A0 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(Entry_1408F8320);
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
        Entry_1408F8320* pNew = (Entry_1408F8320*)sub_0000000140BB4BD0()->Allocate(nCap * sizeof(Entry_1408F8320), 0x10);
        Entry_1408F8320* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1408F8320* pAfter = pFirst + n;
        CopyRange(pPosition, AtOffset(nOldBytes), pAfter);
        sub_00000001408F8320(pData, AtOffset(nOldBytes));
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
