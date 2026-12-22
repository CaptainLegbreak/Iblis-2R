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

struct String_1402A5050
{
    unsigned long long aData[23];

    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
    void MoveFrom(String_1402A5050& tOther);   // 0x0000000140088E90
    __forceinline String_1402A5050& operator=(String_1402A5050&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
struct Element_140834E10
{
    int nKey;                               // 0x00
    String_1402A5050 tText;                 // 0x08

    __forceinline Element_140834E10(Element_140834E10&& tOther) : nKey(tOther.nKey), tText(static_cast<String_1402A5050&&>(tOther.tText)) {}
    __forceinline Element_140834E10& operator=(Element_140834E10&& tOther)
    {
        nKey = tOther.nKey;
        tText = static_cast<String_1402A5050&&>(tOther.tText);
        return *this;
    }
};
void sub_0000000140834E10(Element_140834E10* pFirst, Element_140834E10* pLast);   // 0x0000000140834E10

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408F4530
{
    Element_140834E10* pFirst;                        // 0x00
    Element_140834E10* pAssign;                       // 0x08
    Element_140834E10* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_1408F4530
{
    Element_140834E10* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Element_140834E10* CopyRange(Element_140834E10* p, Element_140834E10* pEnd, Element_140834E10* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_140834E10(static_cast<Element_140834E10&&>(*p));
        return pTo;
    }
    static __forceinline Element_140834E10* CopyTail(Element_140834E10* const& pStart, Element_140834E10* const& pStop, Element_140834E10* const& pInto)
    {
        Element_140834E10* p = pStart;
        Element_140834E10* pEnd = pStop;
        Element_140834E10* pTo = pInto;
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_140834E10(static_cast<Element_140834E10&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Element_140834E10* pFirst, Element_140834E10* pLast, Element_140834E10* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Element_140834E10&&>(*--pLast);
    }
    Gap_1408F4530 InsertGap(Element_140834E10* pPosition, unsigned long long n);
};
extern Vector_1408F4530 g_0000000141E4EC50;   // 0x0000000141E4EC50
// iblis: differs the same object, seen through the types this unit names

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001408F4530
Gap_1408F4530 Vector_1408F4530::InsertGap(Element_140834E10* pPosition, unsigned long long n)
{
    n = 1;                                          // every caller passes 1: LTCG made the count a constant
    Vector_1408F4530* pThis = &g_0000000141E4EC50;
    Gap_1408F4530 tGap;
    unsigned long long nIndex = pPosition - pThis->pData;
    unsigned long long nOldSize = pThis->nSize;
    pThis->nSize += n;
    unsigned long long nNew = pThis->nSize;
    if (nNew <= pThis->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(pThis->pData + (nOldSize - n), pThis->pData + nOldSize, pThis->pData + nOldSize);
            MoveBackward(pPosition, pThis->pData + (nOldSize - n), pThis->pData + nOldSize);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyRange(pPosition, pThis->pData + nOldSize, pThis->pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pThis->pData + nOldSize;
            tGap.pLast = pThis->pData + (nIndex + n);
        }
    }
    else
    {
        unsigned long long& nWanted = nNew;
        unsigned long long nGrown = pThis->nCapacity + (pThis->nCapacity >> 1);
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
        pThis->nCapacity = nCap;
        Element_140834E10* pNew = (Element_140834E10*)sub_0000000140BB4BD0()->Allocate(nCap * sizeof(Element_140834E10), 0x10);
        Element_140834E10* pFirst = CopyRange(pThis->pData, pPosition, pNew);
        Element_140834E10* pAfter = pFirst + n;
        CopyTail(pPosition, pThis->pData + nOldSize, pAfter);
        sub_0000000140834E10(pThis->pData, pThis->pData + nOldSize);
        if (!pThis->bNotOwned)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
