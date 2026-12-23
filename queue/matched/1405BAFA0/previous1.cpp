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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    unsigned long long aData[23];

    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};
struct Array_1405BC490
{
    unsigned long long aData[3];

    Array_1405BC490(Array_1405BC490&& tOther);   // 0x00000001405BC490
};
struct Element_1405C02D0
{
    int nKind;
    String_1402A5050 tText;
    int nValue;
    Array_1405BC490 tBuffer;
    unsigned char bFlag;

    __forceinline Element_1405C02D0(Element_1405C02D0&& tOther) : nKind(tOther.nKind), tText(static_cast<String_1402A5050&&>(tOther.tText)), nValue(tOther.nValue), tBuffer(static_cast<Array_1405BC490&&>(tOther.tBuffer)), bFlag(tOther.bFlag) {}
    Element_1405C02D0& operator=(Element_1405C02D0&& tOther);   // 0x00000001405BAC00
};
Element_1405C02D0* sub_00000001405C0230(Element_1405C02D0* pFirst, Element_1405C02D0* pLast, Element_1405C02D0* pDest);   // 0x00000001405C0230
void sub_00000001405C02D0(Element_1405C02D0* pFirst, Par_E<Element_1405C02D0*> pLast);   // 0x00000001405C02D0
// iblis: differs the same object, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1405BAFA0
{
    Element_1405C02D0* pFirst;                        // 0x00
    Element_1405C02D0* pAssign;                       // 0x08
    Element_1405C02D0* pLast;                         // 0x10
};

static __forceinline const unsigned long long& BlzMax(const unsigned long long& a, const unsigned long long& b)
{
    return b >= a ? b : a;
}

struct Vector_1405BAFA0
{
    Element_1405C02D0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline Element_1405C02D0* AtOffset(unsigned long long n) { return (Element_1405C02D0*)((char*)pData + n); }
    static __forceinline Element_1405C02D0* CopyRange(Element_1405C02D0* const& pStart, Element_1405C02D0* const& pStop, Element_1405C02D0* const& pInto)
    {
        Element_1405C02D0* p = pStart;
        Element_1405C02D0* pEnd = pStop;
        Element_1405C02D0* pTo = pInto;
        return sub_00000001405C0230(p, pEnd, pTo);
    }
    static __forceinline Element_1405C02D0* CopyTail(Element_1405C02D0* const& pStart, Element_1405C02D0* const& pStop, Element_1405C02D0* const& pInto)
    {
        Element_1405C02D0* p = pStart;
        Element_1405C02D0* pEnd = pStop;
        Element_1405C02D0* pTo = pInto;
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Element_1405C02D0(static_cast<Element_1405C02D0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Element_1405C02D0* pFirst, Element_1405C02D0* pLast, Element_1405C02D0* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Element_1405C02D0&&>(*--pLast);
    }
    Gap_1405BAFA0 InsertGap(Element_1405C02D0* pPosition);
};
extern Vector_1405BAFA0 g_0000000141E4B1D8;   // 0x0000000141E4B1D8
// iblis: differs the same object, seen through the types this unit names

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001405BAFA0
Gap_1405BAFA0 Vector_1405BAFA0::InsertGap(Element_1405C02D0* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Vector_1405BAFA0* pThis = &g_0000000141E4B1D8;
    Gap_1405BAFA0 tGap;
    unsigned long long nIndex = pPosition - pThis->pData;
    unsigned long long nOldSize = pThis->nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(Element_1405C02D0);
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
        Element_1405C02D0* pNew = (Element_1405C02D0*)sub_0000000140BB4BD0()->Allocate(nCap * sizeof(Element_1405C02D0), 0x10);
        Element_1405C02D0* pFirst = CopyRange(pThis->pData, pPosition, pNew);
        Element_1405C02D0* pAfter = pFirst + n;
        CopyRange(pPosition, pThis->AtOffset(nOldBytes), pAfter);
        sub_00000001405C02D0(pThis->pData, pThis->AtOffset(nOldBytes));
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
