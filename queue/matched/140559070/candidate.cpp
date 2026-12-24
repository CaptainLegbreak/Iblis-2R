// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0x250-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Object_14050E620
{
    void* aData[74];

    Object_14050E620(Object_14050E620&& tOther);   // 0x000000014050E620
};
struct Object_140558FA0;
void sub_0000000140558FA0(void* pUnused, Object_140558FA0* pTo, Object_140558FA0* pFrom);   // 0x0000000140558FA0

typedef Object_14050E620 Element_140559070;

struct Allocator_140559070;
struct AllocTable_140559070
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140559070* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_140559070
{
    AllocTable_140559070* pTable;
};
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140506A30;
struct Vector_140562070;
void sub_0000000140562070(Vector_140562070* pVector, Element_140506A30* pNew, U64 nSize, U64 nCapacity);   // 0x0000000140562070
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_140559070
{
    Element_140559070* pFirst;              // 0x00
    Element_140559070* pLast;               // 0x08
    Element_140559070* pEnd;                // 0x10

    Element_140559070* sub_0000000140559070(Element_140559070* pWhere, const Element_140559070& tValue);
};

static inline void Move_140559070(Element_140559070* pTo, Element_140559070* pFrom)
{
    new ((void*)pTo) Element_140559070(std::move(*pFrom));
}

// 0x0000000140559070
Element_140559070* Owner_140559070::sub_0000000140559070(Element_140559070* pWhere, const Element_140559070& tValue)
{
    Element_140559070* const pOldFirst = pFirst;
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
    Allocator_140559070* pAllocator = (Allocator_140559070*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_140559070*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_140559070* const pNew = (Element_140559070*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140559070), 8);
    Element_140559070* const pAt = pNew + nWhereOff;
    Element_140559070* const& pNewRecord = pAt;
    sub_0000000140558FA0(nullptr, (Object_140558FA0*)pNewRecord, (Object_140558FA0*)&tValue);
    if (pWhere == pLast)
    {
        Element_140559070* pDest = pNew;
        for (Element_140559070* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_0000000140558FA0(nullptr, (Object_140558FA0*)pDest, (Object_140558FA0*)p);
    }
    else
    {
        Element_140559070* pDest = pNew;
        for (Element_140559070* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_140559070(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140559070* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_140559070(pDest, p);
    }
    sub_0000000140562070((Vector_140562070*)this, (Element_140506A30*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
