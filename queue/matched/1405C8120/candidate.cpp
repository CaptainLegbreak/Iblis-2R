// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0x88-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Value_14057D460
{
    void* aData[17];

    Value_14057D460(Value_14057D460&& tOther);   // 0x000000014057D460
};
struct Record_1405C7F80;
void sub_00000001405C7F80(void* pUnused, Record_1405C7F80* pTo, Record_1405C7F80* pFrom);   // 0x00000001405C7F80

typedef Value_14057D460 Element_1405C8120;

struct Allocator_1405C8120;
struct AllocTable_1405C8120
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1405C8120* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1405C8120
{
    AllocTable_1405C8120* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct FullEntry_1405D0F00;
struct Vector_1405D0F00;
void sub_00000001405D0F00(Vector_1405D0F00* pVector, FullEntry_1405D0F00* pNew, U64 nSize, U64 nCapacity);   // 0x00000001405D0F00
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_1405C8120
{
    Element_1405C8120* pFirst;              // 0x00
    Element_1405C8120* pLast;               // 0x08
    Element_1405C8120* pEnd;                // 0x10

    Element_1405C8120* sub_00000001405C8120(Element_1405C8120* pWhere, const Element_1405C8120& tValue);
};

static inline void Move_1405C8120(Element_1405C8120* pTo, Element_1405C8120* pFrom)
{
    new ((void*)pTo) Element_1405C8120(std::move(*pFrom));
}

// 0x00000001405C8120
Element_1405C8120* Owner_1405C8120::sub_00000001405C8120(Element_1405C8120* pWhere, const Element_1405C8120& tValue)
{
    Element_1405C8120* const pOldFirst = pFirst;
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
    Allocator_1405C8120* pAllocator = (Allocator_1405C8120*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_1405C8120*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_1405C8120* const pNew = (Element_1405C8120*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1405C8120), 8);
    Element_1405C8120* const pAt = pNew + nWhereOff;
    Element_1405C8120* const& pNewRecord = pAt;
    sub_00000001405C7F80(nullptr, (Record_1405C7F80*)pNewRecord, (Record_1405C7F80*)&tValue);
    if (pWhere == pLast)
    {
        Element_1405C8120* pDest = pNew;
        for (Element_1405C8120* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_00000001405C7F80(nullptr, (Record_1405C7F80*)pDest, (Record_1405C7F80*)p);
    }
    else
    {
        Element_1405C8120* pDest = pNew;
        for (Element_1405C8120* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_1405C8120(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_1405C8120* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_1405C8120(pDest, p);
    }
    sub_00000001405D0F00((Vector_1405D0F00*)this, (FullEntry_1405D0F00*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
