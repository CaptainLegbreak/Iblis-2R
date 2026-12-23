// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0x1e8-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Object_1405A1DF0
{
    void* aData[61];

    Object_1405A1DF0(Object_1405A1DF0&& tOther);   // 0x00000001405A1DF0
};
struct Object_1408C5A50
{
    void* aData[61];

    Object_1408C5A50(const Object_1408C5A50& tOther);   // 0x00000001408C5A50
};

typedef Object_1405A1DF0 Element_1408C9430;

struct Allocator_1408C9430;
struct AllocTable_1408C9430
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1408C9430* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1408C9430
{
    AllocTable_1408C9430* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Owner_1405A2080;
struct Vector_1408B77B0;
void sub_00000001408B77B0(Vector_1408B77B0* pVector, Owner_1405A2080* pNew, U64 nSize, U64 nCapacity);   // 0x00000001408B77B0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_1408C9430
{
    Element_1408C9430* pFirst;              // 0x00
    Element_1408C9430* pLast;               // 0x08
    Element_1408C9430* pEnd;                // 0x10

    Element_1408C9430* sub_00000001408C9430(Element_1408C9430* pWhere, Element_1408C9430&& tValue);
};

static inline void Move_1408C9430(Element_1408C9430* pTo, Element_1408C9430* pFrom)
{
    new ((void*)pTo) Element_1408C9430(std::move(*pFrom));
}

// 0x00000001408C9430
Element_1408C9430* Owner_1408C9430::sub_00000001408C9430(Element_1408C9430* pWhere, Element_1408C9430&& tValue)
{
    Element_1408C9430* const pOldFirst = pFirst;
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
    Allocator_1408C9430* pAllocator = (Allocator_1408C9430*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_1408C9430*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_1408C9430* const pNew = (Element_1408C9430*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1408C9430), 8);
    Element_1408C9430* const pAt = pNew + nWhereOff;
    Element_1408C9430* const& pNewRecord = pAt;
    Move_1408C9430(pNewRecord, &tValue);
    if (pWhere == pLast)
    {
        Element_1408C9430* pDest = pNew;
        for (Element_1408C9430* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            new ((void*)pDest) Object_1408C5A50(*(const Object_1408C5A50*)p);
    }
    else
    {
        Element_1408C9430* pDest = pNew;
        for (Element_1408C9430* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_1408C9430(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_1408C9430* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_1408C9430(pDest, p);
    }
    sub_00000001408B77B0((Vector_1408B77B0*)this, (Owner_1405A2080*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
