// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0x1e8-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Object_1405334C0
{
    void* aData[61];

    Object_1405334C0(Object_1405334C0&& tOther);   // 0x00000001405334C0
};
struct Object_140854550
{
    void* aData[61];

    Object_140854550(const Object_140854550& tOther);   // 0x0000000140854550
};

typedef Object_1405334C0 Element_140857F30;

struct Allocator_140857F30;
struct AllocTable_140857F30
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140857F30* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_140857F30
{
    AllocTable_140857F30* pTable;
};
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Owner_140533750;
struct Vector_140846330;
void sub_0000000140846330(Vector_140846330* pVector, Owner_140533750* pNew, U64 nSize, U64 nCapacity);   // 0x0000000140846330
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_140857F30
{
    Element_140857F30* pFirst;              // 0x00
    Element_140857F30* pLast;               // 0x08
    Element_140857F30* pEnd;                // 0x10

    Element_140857F30* sub_0000000140857F30(Element_140857F30* pWhere, Element_140857F30&& tValue);
};

static inline void Move_140857F30(Element_140857F30* pTo, Element_140857F30* pFrom)
{
    new ((void*)pTo) Element_140857F30(std::move(*pFrom));
}

// 0x0000000140857F30
Element_140857F30* Owner_140857F30::sub_0000000140857F30(Element_140857F30* pWhere, Element_140857F30&& tValue)
{
    Element_140857F30* const pOldFirst = pFirst;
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
    Allocator_140857F30* pAllocator = (Allocator_140857F30*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_140857F30*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_140857F30* const pNew = (Element_140857F30*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140857F30), 8);
    Element_140857F30* const pAt = pNew + nWhereOff;
    Element_140857F30* const& pNewRecord = pAt;
    Move_140857F30(pNewRecord, &tValue);
    if (pWhere == pLast)
    {
        Element_140857F30* pDest = pNew;
        for (Element_140857F30* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            new ((void*)pDest) Object_140854550(*(const Object_140854550*)p);
    }
    else
    {
        Element_140857F30* pDest = pNew;
        for (Element_140857F30* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_140857F30(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140857F30* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_140857F30(pDest, p);
    }
    sub_0000000140846330((Vector_140846330*)this, (Owner_140533750*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
