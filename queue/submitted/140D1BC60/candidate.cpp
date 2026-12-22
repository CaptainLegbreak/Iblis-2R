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

struct Element_0000000140CB9220
{
    unsigned long long aData[0x1E8 / 8];

    Element_0000000140CB9220(Element_0000000140CB9220&& tOther);   // 0x0000000140D1B2C0
    Element_0000000140CB9220& operator=(Element_0000000140CB9220&& tOther);   // 0x0000000140D1C4E0
};
void sub_0000000140CB9220(Element_0000000140CB9220* pFirst, Element_0000000140CB9220* pLast);   // 0x0000000140CB9220

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140D1BC60
{
    Element_0000000140CB9220* pFirst;                        // 0x00
    Element_0000000140CB9220* pAssign;                       // 0x08
    Element_0000000140CB9220* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_140D1BC60
{
    Element_0000000140CB9220* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Element_0000000140CB9220* CopyRange(Element_0000000140CB9220* p, Element_0000000140CB9220* pEnd, Element_0000000140CB9220* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_0000000140CB9220(static_cast<Element_0000000140CB9220&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Element_0000000140CB9220* pFirst, Element_0000000140CB9220* pLast, Element_0000000140CB9220* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Element_0000000140CB9220&&>(*--pLast);
    }
    Gap_140D1BC60 InsertGap(Element_0000000140CB9220* pPosition, unsigned long long n);
};

// Makes room for n elements at a position, growing the array when it is full.
// 0x0000000140D1BC60
Gap_140D1BC60 Vector_140D1BC60::InsertGap(Element_0000000140CB9220* pPosition, unsigned long long n)
{
    Gap_140D1BC60 tGap;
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
        unsigned long long& nWanted = nNew;
        unsigned long long nGrown = nCapacity + (nCapacity >> 1);
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
        nCapacity = nCap;
        Element_0000000140CB9220* pNew = (Element_0000000140CB9220*)sub_0000000140BB4BD0()->Allocate(nCap * sizeof(Element_0000000140CB9220), 0x10);
        Element_0000000140CB9220* pFirst = CopyRange(pData, pPosition, pNew);
        Element_0000000140CB9220* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        sub_0000000140CB9220(pData, pData + nOldSize);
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
