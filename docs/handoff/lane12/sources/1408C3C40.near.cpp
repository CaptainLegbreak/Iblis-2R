// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0xb8-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct String_1402A5050
{
    void* aData[23];

    __forceinline String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&tOther); }
    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};

typedef String_1402A5050 Element_1408C3C40;

struct Allocator_1408C3C40;
struct AllocTable_1408C3C40
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1408C3C40* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1408C3C40
{
    AllocTable_1408C3C40* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B7C10;
struct Vector_1408B7C10;
void sub_00000001408B7C10(Vector_1408B7C10* pVector, Element_1408B7C10* pNew, U64 nSize, U64 nCapacity);   // 0x00000001408B7C10
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_1408C3C40
{
    Element_1408C3C40* pFirst;              // 0x00
    Element_1408C3C40* pLast;               // 0x08
    Element_1408C3C40* pEnd;                // 0x10

    Element_1408C3C40* sub_00000001408C3C40(Element_1408C3C40* pWhere, Element_1408C3C40&& tValue);
};

static inline void Move_1408C3C40(Element_1408C3C40* pTo, Element_1408C3C40* pFrom)
{
    new ((void*)pTo) Element_1408C3C40(std::move(*pFrom));
}

// 0x00000001408C3C40
Element_1408C3C40* Owner_1408C3C40::sub_00000001408C3C40(Element_1408C3C40* pWhere, Element_1408C3C40&& tValue)
{
    Element_1408C3C40* const pOldFirst = pFirst;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pLast - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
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
    Allocator_1408C3C40* pAllocator = (Allocator_1408C3C40*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_1408C3C40*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_1408C3C40* const pNew = (Element_1408C3C40*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1408C3C40), 8);
    Element_1408C3C40* const pAt = pNew + nWhereOff;
    Element_1408C3C40* const& pNewRecord = pAt;
    Move_1408C3C40(pNewRecord, &tValue);
    if (pWhere == pLast)
    {
        Element_1408C3C40* pDest = pNew;
        for (Element_1408C3C40* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            new ((void*)pDest) Element_1408C3C40(*(const Element_1408C3C40*)p);
    }
    else
    {
        Element_1408C3C40* pDest = pNew;
        for (Element_1408C3C40* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_1408C3C40(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_1408C3C40* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_1408C3C40(pDest, p);
    }
    sub_00000001408B7C10((Vector_1408B7C10*)this, (Element_1408B7C10*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
