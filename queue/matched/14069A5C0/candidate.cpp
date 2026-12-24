// iblis: std:c++17
// std::vector<hash table>::emplace_back() with a default-constructed table (8 buckets, max load 1.0), reallocation inlined; returns the new table.
typedef unsigned long long U64;

struct Allocator_14069A5C0;
struct AllocTable_14069A5C0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14069A5C0* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_14069A5C0
{
    AllocTable_14069A5C0* pTable;
};
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Node_14068E0F0;
struct Table_14068E0F0
{
    U64 nBuckets;                           // 0x00
    Node_14068E0F0** ppBuckets;             // 0x08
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
void sub_000000014068E0F0(void* pUnused, Table_14068E0F0* pTo, const Table_14068E0F0* pFrom);   // 0x000000014068E0F0
Table_14068E0F0* sub_000000014054CBD0(void* pUnused, Table_14068E0F0* pFirst, Table_14068E0F0* pLast, Table_14068E0F0* pDest);   // 0x000000014054CBD0

struct Element_140685E70;
struct Vector_1406899A0;
void sub_000000014068F400(Vector_1406899A0* pVector, Element_140685E70* pNew, U64 nSize, U64 nCapacity);   // 0x000000014068F400
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout


struct Backout_14069A5C0
{
    Table_14068E0F0* pFirst;
    Table_14068E0F0* pLast;

    void Emplace(void* pAllocator, const Table_14068E0F0& tValue)
    {
        sub_000000014068E0F0(pAllocator, pLast, &tValue);
        ++pLast;
    }
    Table_14068E0F0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

struct Owner_14069A5C0
{
    Table_14068E0F0* pFirst;                // 0x00
    Table_14068E0F0* pLast;                 // 0x08
    Table_14068E0F0* pEnd;                  // 0x10

    Table_14068E0F0* sub_000000014069A5C0();
};

// 0x000000014069A5C0
Table_14068E0F0* Owner_14069A5C0::sub_000000014069A5C0()
{
    Table_14068E0F0* pWhere = pLast;
    Table_14068E0F0* const pCapacityEnd = pEnd;
    if (pWhere != pCapacityEnd)
    {
        pWhere->Init();
        Table_14068E0F0* pResult = pLast;
        ++pLast;
        return pResult;
    }
    Table_14068E0F0* const pOldFirst = pFirst;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pLast - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_0000000140177220();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = pEnd - pOldFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    Allocator_14069A5C0* pAllocator = (Allocator_14069A5C0*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_14069A5C0*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Table_14068E0F0* const pNew = (Table_14068E0F0*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Table_14068E0F0), 8);
    (pNew + nWhereOff)->Init();
    if (pWhere == pLast)
    {
        Table_14068E0F0* pDest = pNew;
        for (Table_14068E0F0* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_000000014068E0F0(nullptr, pDest, p);
    }
    else
    {
        sub_000000014054CBD0(nullptr, pFirst, pWhere, pNew);
        sub_000000014054CBD0(nullptr, pWhere, pLast, pNew + nWhereOff + 1);
    }
    sub_000000014068F400((Vector_1406899A0*)this, (Element_140685E70*)pNew, nNewSize, nNewCapacity);
    return pNew + nWhereOff;
}
