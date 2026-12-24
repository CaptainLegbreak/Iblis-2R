// iblis: std:c++17
#include <new>

// Non-original: an argument passed as a class of one member; only the order of the register loads depends on it.
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };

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
};
struct Array_14054D9C0
{
    unsigned long long aData[3];

    Array_14054D9C0(Array_14054D9C0&& tOther);   // 0x000000014054D9C0
};
struct Element_140551860
{
    int nKind;
    String_14025D300 tText;
    int nValue;
    Array_14054D9C0 tBuffer;
    unsigned char bFlag;

    __forceinline Element_140551860(Element_140551860&& tOther) : nKind(tOther.nKind), tText(static_cast<String_14025D300&&>(tOther.tText)), nValue(tOther.nValue), tBuffer(static_cast<Array_14054D9C0&&>(tOther.tBuffer)), bFlag(tOther.bFlag) {}
    Element_140551860& operator=(Element_140551860&& tOther);   // 0x000000014054C130
};
Element_140551860* sub_00000001405517C0(Element_140551860* pFirst, Element_140551860* pLast, Element_140551860* pDest);   // 0x00000001405517C0
void sub_0000000140551860(Element_140551860* pFirst, Par_E<Element_140551860*> pLast);   // 0x0000000140551860
// iblis: differs the same object, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14054C4D0
{
    Element_140551860* pFirst;                        // 0x00
    Element_140551860* pAssign;                       // 0x08
    Element_140551860* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Array_14152C430
{
    Element_140551860* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline Element_140551860* AtOffset(unsigned long long n) { return (Element_140551860*)((char*)pData + n); }
    static __forceinline Element_140551860* CopyRange(Element_140551860* const& pStart, Element_140551860* const& pStop, Element_140551860* const& pInto)
    {
        Element_140551860* p = pStart;
        Element_140551860* pEnd = pStop;
        Element_140551860* pTo = pInto;
        return sub_00000001405517C0(p, pEnd, pTo);
    }
    static __forceinline Element_140551860* CopyTail(Element_140551860* const& pStart, Element_140551860* const& pStop, Element_140551860* const& pInto)
    {
        Element_140551860* p = pStart;
        Element_140551860* pEnd = pStop;
        Element_140551860* pTo = pInto;
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_140551860(static_cast<Element_140551860&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Element_140551860* pFirst, Element_140551860* pLast, Element_140551860* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Element_140551860&&>(*--pLast);
    }
    Gap_14054C4D0 InsertGap(Element_140551860* pPosition);
};
extern Array_14152C430 g_0000000141D5BF28;   // 0x0000000141D5BF28

// Makes room for one element at a position, growing the array when it is full.
// 0x000000014054C4D0
Gap_14054C4D0 Array_14152C430::InsertGap(Element_140551860* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Array_14152C430* pThis = &g_0000000141D5BF28;
    Gap_14054C4D0 tGap;
    unsigned long long nIndex = pPosition - pThis->pData;
    unsigned long long nOldSize = pThis->nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(Element_140551860);
    pThis->nSize += n;
    unsigned long long nNew = pThis->nSize;
    if (nNew <= pThis->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(pThis->pData + (nOldSize - n), pThis->AtOffset(nOldBytes), pThis->AtOffset(nOldBytes));
            MoveBackward(pPosition, pThis->pData + (nOldSize - n), pThis->AtOffset(nOldBytes));
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyTail(pPosition, pThis->AtOffset(nOldBytes), pThis->pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pThis->AtOffset(nOldBytes);
            tGap.pLast = pThis->pData + (nIndex + n);
        }
    }
    else
    {
        unsigned long long& nWanted = nNew;
        unsigned long long nGrown = pThis->nCapacity + (pThis->nCapacity >> 1);
        // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
        for (unsigned long long nOnce = 1; nOnce; --nOnce) {}
        unsigned long long nCap = nWanted;
        nCap = BlzMax(nCap, nGrown);
        pThis->nCapacity = nCap;
        Element_140551860* pNew = (Element_140551860*)sub_0000000140B3AC60()->Allocate(nCap * sizeof(Element_140551860), 0x10);
        Element_140551860* pFirst = CopyRange(pThis->pData, pPosition, pNew);
        Element_140551860* pAfter = pFirst + n;
        CopyRange(pPosition, pThis->AtOffset(nOldBytes), pAfter);
        sub_0000000140551860(pThis->pData, pThis->AtOffset(nOldBytes));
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
