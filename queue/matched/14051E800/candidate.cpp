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

struct String_14051E800
{
    unsigned long long aData[7];

    void MoveFrom(String_14051E800& tOther);   // 0x0000000140088E90
    String_14051E800& operator=(String_14051E800&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
struct Texts_14051E800
{
    String_14051E800 aText[3];
};
struct sub_000000014051E4F0_Entry
{
    int nKey;                               // 0x00
    Texts_14051E800 tTexts;                         // 0x08
};
sub_000000014051E4F0_Entry* sub_000000014051ED10(const sub_000000014051E4F0_Entry* pFirst, const sub_000000014051E4F0_Entry* pLast, sub_000000014051E4F0_Entry* pDest);   // 0x000000014051ED10
// iblis: differs the same object, seen through the types this unit names
void sub_000000014051E4F0(sub_000000014051E4F0_Entry* pFirst, sub_000000014051E4F0_Entry* pLast);   // 0x000000014051E4F0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14051E800
{
    sub_000000014051E4F0_Entry* pFirst;                        // 0x00
    sub_000000014051E4F0_Entry* pAssign;                       // 0x08
    sub_000000014051E4F0_Entry* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_14051E800
{
    sub_000000014051E4F0_Entry* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline sub_000000014051E4F0_Entry* AtOffset(unsigned long long n) { return (sub_000000014051E4F0_Entry*)((char*)pData + n); }
    static __forceinline sub_000000014051E4F0_Entry* CopyRange(sub_000000014051E4F0_Entry* p, sub_000000014051E4F0_Entry* pEnd, sub_000000014051E4F0_Entry* pTo)
    {
        return sub_000000014051ED10(p, pEnd, pTo);
    }
    static __forceinline void MoveBackward(sub_000000014051E4F0_Entry* pFirst, sub_000000014051E4F0_Entry* pLast, sub_000000014051E4F0_Entry* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<sub_000000014051E4F0_Entry&&>(*--pLast);
    }
    Gap_14051E800 InsertGap(sub_000000014051E4F0_Entry* pPosition);
};

// Makes room for one element at a position, growing the array when it is full.
// 0x000000014051E800
Gap_14051E800 Vector_14051E800::InsertGap(sub_000000014051E4F0_Entry* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_14051E800 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(sub_000000014051E4F0_Entry);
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
            CopyRange(pPosition, AtOffset(nOldBytes), pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pData + nOldSize;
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
        sub_000000014051E4F0_Entry* pNew = (sub_000000014051E4F0_Entry*)sub_0000000140BB4BD0()->Allocate(nCap * sizeof(sub_000000014051E4F0_Entry), 0x10);
        sub_000000014051E4F0_Entry* pFirst = CopyRange(pData, pPosition, pNew);
        sub_000000014051E4F0_Entry* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        sub_000000014051E4F0(pData, pData + nOldSize);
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
