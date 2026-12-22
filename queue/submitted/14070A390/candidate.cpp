// iblis: std:c++17
// std::vector<hash table>::emplace_back() with a default-constructed table (8 buckets, max load 1.0), reallocation inlined; returns the new table.
typedef unsigned long long U64;

struct Allocator_14070A390;
struct AllocTable_14070A390
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14070A390* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_14070A390
{
    AllocTable_14070A390* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Node_1406FDE10;
struct Table_1406FDE10
{
    U64 nBuckets;                           // 0x00
    Node_1406FDE10** ppBuckets;             // 0x08
    U64 nSize;                              // 0x10
    float fMaxLoadFactor;                   // 0x18
    unsigned int nUnk1C;                    // 0x1C

    void Init()
    {
        fMaxLoadFactor = 1.0f;
        nUnk1C = 0;
        nSize = 0;
        ppBuckets = nullptr;
        nBuckets = 8;
    }
};
void sub_00000001406FDE10(void* pUnused, Table_1406FDE10* pTo, const Table_1406FDE10* pFrom);   // 0x00000001406FDE10
Table_1406FDE10* sub_00000001405BB6A0(void* pUnused, Table_1406FDE10* pFirst, Table_1406FDE10* pLast, Table_1406FDE10* pDest);   // 0x00000001405BB6A0

struct Element_1406F5AA0;
struct Vector_1406F95D0;
void sub_00000001406FF030(Vector_1406F95D0* pVector, Element_1406F5AA0* pNew, U64 nSize, U64 nCapacity);   // 0x00000001406FF030
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout


struct Owner_14070A390
{
    Table_1406FDE10* pFirst;                // 0x00
    Table_1406FDE10* pLast;                 // 0x08
    Table_1406FDE10* pEnd;                  // 0x10

    Table_1406FDE10* sub_000000014070A390();
};

// 0x000000014070A390
Table_1406FDE10* Owner_14070A390::sub_000000014070A390()
{
    Table_1406FDE10* pWhere = pLast;
    Table_1406FDE10* const pCapacityEnd = pEnd;
    if (pWhere != pCapacityEnd)
    {
        pWhere->Init();
        Table_1406FDE10* pResult = pLast;
        ++pLast;
        return pResult;
    }
    Table_1406FDE10* const pOldFirst = pFirst;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pLast - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = pEnd - pOldFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    Allocator_14070A390* pAllocator = (Allocator_14070A390*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_14070A390*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Table_1406FDE10* const pNew = (Table_1406FDE10*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Table_1406FDE10), 8);
    (pNew + nWhereOff)->Init();
    if (pWhere == pLast)
    {
        Table_1406FDE10* pDest = pNew;
        for (Table_1406FDE10* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_00000001406FDE10(nullptr, pDest, p);
    }
    else
    {
        sub_00000001405BB6A0(nullptr, pFirst, pWhere, pNew);
        sub_00000001405BB6A0(nullptr, pWhere, pLast, pNew + nWhereOff + 1);
    }
    sub_00000001406FF030((Vector_1406F95D0*)this, (Element_1406F5AA0*)pNew, nNewSize, nNewCapacity);
    return pNew + nWhereOff;
}
