// iblis: std:c++17
// std::vector<record>::_Emplace_reallocate for a 0xd8-byte record: builds the new one, copies or moves the rest; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct Obj_14057C9C0
{
    void* aData[27];

    Obj_14057C9C0(Obj_14057C9C0&& tOther);   // 0x000000014057C9C0
};
struct Element_1408B7E80;
void sub_00000001408B7E80(void* pUnused, const Element_1408B7E80* pFirst, const Element_1408B7E80* pLast, Element_1408B7E80* pDest);   // 0x00000001408B7E80

typedef Obj_14057C9C0 Element_1408BF390;

struct Allocator_1408BF390;
struct AllocTable_1408BF390
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1408BF390* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1408BF390
{
    AllocTable_1408BF390* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Object_14057CA60;
struct Vector_1408B7DE0;
void sub_00000001408B7DE0(Vector_1408B7DE0* pVector, Object_14057CA60* pNew, U64 nSize, U64 nCapacity);   // 0x00000001408B7DE0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_1408BF390
{
    Element_1408BF390* pFirst;              // 0x00
    Element_1408BF390* pLast;               // 0x08
    Element_1408BF390* pEnd;                // 0x10

    Element_1408BF390* sub_00000001408BF390(Element_1408BF390* pWhere, Element_1408BF390&& tValue);
};

static inline void Move_1408BF390(Element_1408BF390* pTo, Element_1408BF390* pFrom)
{
    new ((void*)pTo) Element_1408BF390(std::move(*pFrom));
}

// 0x00000001408BF390
Element_1408BF390* Owner_1408BF390::sub_00000001408BF390(Element_1408BF390* pWhere, Element_1408BF390&& tValue)
{
    Element_1408BF390* const pOldFirst = pFirst;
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
    Allocator_1408BF390* pAllocator = (Allocator_1408BF390*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_1408BF390*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_1408BF390* const pNew = (Element_1408BF390*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_1408BF390), 8);
    Element_1408BF390* const pAt = pNew + nWhereOff;
    Element_1408BF390* const& pNewRecord = pAt;
    Move_1408BF390(pNewRecord, &tValue);
    if (pWhere == pLast)
    {
        sub_00000001408B7E80(nullptr, (const Element_1408B7E80*)pFirst, (const Element_1408B7E80*)pLast, (Element_1408B7E80*)pNew);
    }
    else
    {
        Element_1408BF390* pDest = pNew;
        for (Element_1408BF390* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_1408BF390(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_1408BF390* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_1408BF390(pDest, p);
    }
    sub_00000001408B7DE0((Vector_1408B7DE0*)this, (Object_14057CA60*)pNew, nSize, nNewCapacity);
    return pNewRecord;
}
