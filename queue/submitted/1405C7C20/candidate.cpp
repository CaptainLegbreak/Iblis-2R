// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0x250-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Object_14057D030
{
    void* aData[74];

    Object_14057D030(Object_14057D030&& tOther);   // 0x000000014057D030
};
struct Object_1405C7B50;
void sub_00000001405C7B50(void* pUnused, Object_1405C7B50* pTo, Object_1405C7B50* pFrom);   // 0x00000001405C7B50

typedef Object_14057D030 Element_1405C7C20;

struct Allocator_1405C7C20;
struct AllocTable_1405C7C20
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1405C7C20* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1405C7C20
{
    AllocTable_1405C7C20* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_140575440;
struct Vector_1405D0C20;
void sub_00000001405D0C20(Vector_1405D0C20* pVector, Element_140575440* pNew, U64 nSize, U64 nCapacity);   // 0x00000001405D0C20
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_1405C7C20
{
    Element_1405C7C20* pFirst;              // 0x00
    Element_1405C7C20* pLast;               // 0x08
    Element_1405C7C20* pEnd;                // 0x10

    Element_1405C7C20* sub_00000001405C7C20(Element_1405C7C20* pWhere, const Element_1405C7C20& tValue);
};

static inline void Move_1405C7C20(Element_1405C7C20* pTo, Element_1405C7C20* pFrom)
{
    new ((void*)pTo) Element_1405C7C20(std::move(*pFrom));
}

// 0x00000001405C7C20
Element_1405C7C20* Owner_1405C7C20::sub_00000001405C7C20(Element_1405C7C20* pWhere, const Element_1405C7C20& tValue)
{
    Element_1405C7C20* const pOldFirst = pFirst;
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
    Allocator_1405C7C20* pAllocator = (Allocator_1405C7C20*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_1405C7C20*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_1405C7C20* const pNew = (Element_1405C7C20*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1405C7C20), 8);
    Element_1405C7C20* const pAt = pNew + nWhereOff;
    Element_1405C7C20* const& pNewRecord = pAt;
    sub_00000001405C7B50(nullptr, (Object_1405C7B50*)pNewRecord, (Object_1405C7B50*)&tValue);
    if (pWhere == pLast)
    {
        Element_1405C7C20* pDest = pNew;
        for (Element_1405C7C20* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_00000001405C7B50(nullptr, (Object_1405C7B50*)pDest, (Object_1405C7B50*)p);
    }
    else
    {
        Element_1405C7C20* pDest = pNew;
        for (Element_1405C7C20* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_1405C7C20(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_1405C7C20* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_1405C7C20(pDest, p);
    }
    sub_00000001405D0C20((Vector_1405D0C20*)this, (Element_140575440*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
