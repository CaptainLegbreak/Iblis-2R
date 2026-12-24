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

struct String_14025D300
{
    unsigned long long aData[23];

    String_14025D300(String_14025D300&& tOther);   // 0x000000014025D300
    void MoveFrom(String_14025D300& tOther);   // 0x000000014007A040
    __forceinline String_14025D300& operator=(String_14025D300&& tOther)
    {
        MoveFrom(tOther);
        return *this;
    }
};
struct Element_1407C3CD0
{
    int nKey;                               // 0x00
    String_14025D300 tText;                 // 0x08

    __forceinline Element_1407C3CD0(Element_1407C3CD0&& tOther) : nKey(tOther.nKey), tText(static_cast<String_14025D300&&>(tOther.tText)) {}
    __forceinline Element_1407C3CD0& operator=(Element_1407C3CD0&& tOther)
    {
        nKey = tOther.nKey;
        tText = static_cast<String_14025D300&&>(tOther.tText);
        return *this;
    }
};
void sub_00000001407C3CD0(Element_1407C3CD0* pFirst, Element_1407C3CD0* pLast);   // 0x00000001407C3CD0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140883100
{
    Element_1407C3CD0* pFirst;                        // 0x00
    Element_1407C3CD0* pAssign;                       // 0x08
    Element_1407C3CD0* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Array_14152D010
{
    Element_1407C3CD0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Element_1407C3CD0* CopyRange(Element_1407C3CD0* p, Element_1407C3CD0* pEnd, Element_1407C3CD0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_1407C3CD0(static_cast<Element_1407C3CD0&&>(*p));
        return pTo;
    }
    static __forceinline Element_1407C3CD0* CopyTail(Element_1407C3CD0* const& pStart, Element_1407C3CD0* const& pStop, Element_1407C3CD0* const& pInto)
    {
        Element_1407C3CD0* p = pStart;
        Element_1407C3CD0* pEnd = pStop;
        Element_1407C3CD0* pTo = pInto;
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_1407C3CD0(static_cast<Element_1407C3CD0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Element_1407C3CD0* pFirst, Element_1407C3CD0* pLast, Element_1407C3CD0* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Element_1407C3CD0&&>(*--pLast);
    }
    Gap_140883100 InsertGap(Element_1407C3CD0* pPosition, unsigned long long n);
};
extern Array_14152D010 g_0000000141D5F9A0;   // 0x0000000141D5F9A0

// Makes room for one element at a position, growing the array when it is full.
// 0x0000000140883100
Gap_140883100 Array_14152D010::InsertGap(Element_1407C3CD0* pPosition, unsigned long long n)
{
    n = 1;                                          // every caller passes 1: LTCG made the count a constant
    Array_14152D010* pThis = &g_0000000141D5F9A0;
    Gap_140883100 tGap;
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
        Element_1407C3CD0* pNew = (Element_1407C3CD0*)sub_0000000140B3AC60()->Allocate(nCap * sizeof(Element_1407C3CD0), 0x10);
        Element_1407C3CD0* pFirst = CopyRange(pThis->pData, pPosition, pNew);
        Element_1407C3CD0* pAfter = pFirst + n;
        CopyTail(pPosition, pThis->pData + nOldSize, pAfter);
        sub_00000001407C3CD0(pThis->pData, pThis->pData + nOldSize);
        if (!pThis->bNotOwned)
        {
            void* pMemory = pThis->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
