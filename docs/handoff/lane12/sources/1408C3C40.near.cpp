// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0xb8-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

struct String_14025D300
{
    void* aData[23];

    __forceinline String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&tOther); }
    String_14025D300(String_14025D300&& tOther);   // 0x000000014025D300
};

typedef String_14025D300 Element_140852740;

struct Allocator_140852740;
struct AllocTable_140852740
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140852740* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_140852740
{
    AllocTable_140852740* pTable;
};
struct IAllocator_1404CEF10;
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140846710;
struct Vector_140846710;
void sub_0000000140846710(Vector_140846710* pVector, Element_140846710* pNew, U64 nSize, U64 nCapacity);   // 0x0000000140846710
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_140852740
{
    Element_140852740* pFirst;              // 0x00
    Element_140852740* pLast;               // 0x08
    Element_140852740* pEnd;                // 0x10

    Element_140852740* sub_0000000140852740(Element_140852740* pWhere, Element_140852740&& tValue);
};

static inline void Move_140852740(Element_140852740* pTo, Element_140852740* pFrom)
{
    new ((void*)pTo) Element_140852740(std::move(*pFrom));
}

// 0x0000000140852740
Element_140852740* Owner_140852740::sub_0000000140852740(Element_140852740* pWhere, Element_140852740&& tValue)
{
    Element_140852740* const pOldFirst = pFirst;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pLast - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_0000000140177220();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = pEnd - pOldFirst;
    U64 nNewCapacity = nMax;
    const U64& nSize = nNewSize;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nSize)
            nNewCapacity = nSize;
    }
    Allocator_140852740* pAllocator = (Allocator_140852740*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_140852740*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_140852740* const pNew = (Element_140852740*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140852740), 8);
    Element_140852740* const pAt = pNew + nWhereOff;
    Element_140852740* const& pNewRecord = pAt;
    Move_140852740(pNewRecord, &tValue);
    if (pWhere == pLast)
    {
        Element_140852740* pDest = pNew;
        for (Element_140852740* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            new ((void*)pDest) Element_140852740(*(const Element_140852740*)p);
    }
    else
    {
        Element_140852740* pDest = pNew;
        for (Element_140852740* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_140852740(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140852740* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_140852740(pDest, p);
    }
    sub_0000000140846710((Vector_140846710*)this, (Element_140846710*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
