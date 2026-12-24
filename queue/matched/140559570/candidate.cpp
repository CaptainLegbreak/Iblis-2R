// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0x88-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Value_14050EA50
{
    void* aData[17];

    Value_14050EA50(Value_14050EA50&& tOther);   // 0x000000014050EA50
};
struct Record_1405593D0;
void sub_00000001405593D0(void* pUnused, Record_1405593D0* pTo, Record_1405593D0* pFrom);   // 0x00000001405593D0

typedef Value_14050EA50 Element_140559570;

struct Allocator_140559570;
struct AllocTable_140559570
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140559570* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_140559570
{
    AllocTable_140559570* pTable;
};
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct FullEntry_140562350;
struct Vector_140562350;
void sub_0000000140562350(Vector_140562350* pVector, FullEntry_140562350* pNew, U64 nSize, U64 nCapacity);   // 0x0000000140562350
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_140559570
{
    Element_140559570* pFirst;              // 0x00
    Element_140559570* pLast;               // 0x08
    Element_140559570* pEnd;                // 0x10

    Element_140559570* sub_0000000140559570(Element_140559570* pWhere, const Element_140559570& tValue);
};

static inline void Move_140559570(Element_140559570* pTo, Element_140559570* pFrom)
{
    new ((void*)pTo) Element_140559570(std::move(*pFrom));
}

// 0x0000000140559570
Element_140559570* Owner_140559570::sub_0000000140559570(Element_140559570* pWhere, const Element_140559570& tValue)
{
    Element_140559570* const pOldFirst = pFirst;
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
    Allocator_140559570* pAllocator = (Allocator_140559570*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_140559570*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_140559570* const pNew = (Element_140559570*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140559570), 8);
    Element_140559570* const pAt = pNew + nWhereOff;
    Element_140559570* const& pNewRecord = pAt;
    sub_00000001405593D0(nullptr, (Record_1405593D0*)pNewRecord, (Record_1405593D0*)&tValue);
    if (pWhere == pLast)
    {
        Element_140559570* pDest = pNew;
        for (Element_140559570* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_00000001405593D0(nullptr, (Record_1405593D0*)pDest, (Record_1405593D0*)p);
    }
    else
    {
        Element_140559570* pDest = pNew;
        for (Element_140559570* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_140559570(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140559570* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_140559570(pDest, p);
    }
    sub_0000000140562350((Vector_140562350*)this, (FullEntry_140562350*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
