// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0xd8-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Obj_14050DFB0
{
    void* aData[27];

    Obj_14050DFB0(Obj_14050DFB0&& tOther);   // 0x000000014050DFB0
};
struct Element_140846980;
void sub_0000000140846980(void* pUnused, const Element_140846980* pFirst, const Element_140846980* pLast, Element_140846980* pDest);   // 0x0000000140846980

typedef Obj_14050DFB0 Element_14084DE90;

struct Allocator_14084DE90;
struct AllocTable_14084DE90
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14084DE90* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_14084DE90
{
    AllocTable_14084DE90* pTable;
};
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Object_14050E050;
struct Vector_1408468E0;
void sub_00000001408468E0(Vector_1408468E0* pVector, Object_14050E050* pNew, U64 nSize, U64 nCapacity);   // 0x00000001408468E0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_14084DE90
{
    Element_14084DE90* pFirst;              // 0x00
    Element_14084DE90* pLast;               // 0x08
    Element_14084DE90* pEnd;                // 0x10

    Element_14084DE90* sub_000000014084DE90(Element_14084DE90* pWhere, Element_14084DE90&& tValue);
};

static inline void Move_14084DE90(Element_14084DE90* pTo, Element_14084DE90* pFrom)
{
    new ((void*)pTo) Element_14084DE90(std::move(*pFrom));
}

// 0x000000014084DE90
Element_14084DE90* Owner_14084DE90::sub_000000014084DE90(Element_14084DE90* pWhere, Element_14084DE90&& tValue)
{
    Element_14084DE90* const pOldFirst = pFirst;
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
    Allocator_14084DE90* pAllocator = (Allocator_14084DE90*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_14084DE90*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_14084DE90* const pNew = (Element_14084DE90*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_14084DE90), 8);
    Element_14084DE90* const pAt = pNew + nWhereOff;
    Element_14084DE90* const& pNewRecord = pAt;
    Move_14084DE90(pNewRecord, &tValue);
    if (pWhere == pLast)
    {
        sub_0000000140846980(nullptr, (const Element_140846980*)pFirst, (const Element_140846980*)pLast, (Element_140846980*)pNew);
    }
    else
    {
        Element_14084DE90* pDest = pNew;
        for (Element_14084DE90* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_14084DE90(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_14084DE90* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_14084DE90(pDest, p);
    }
    sub_00000001408468E0((Vector_1408468E0*)this, (Object_14050E050*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
