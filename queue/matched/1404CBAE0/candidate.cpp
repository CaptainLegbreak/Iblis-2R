#include <new>
using U64 = unsigned long long;
struct IAllocator_415AEB00 { virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1404CBAE0;
struct AllocatorTable_1404CBAE0 { void* pSlot0; void* (*Allocate)(Allocator_1404CBAE0*, U64, U64); };
struct Allocator_1404CBAE0 { AllocatorTable_1404CBAE0* pTable; };

// A pointer pair, such as an object and its count block, that is handed over on move.
struct Handle_1404CBAE0
{
    void* p;
    void* pCount;
    Handle_1404CBAE0(Handle_1404CBAE0&& tFrom) : p(tFrom.p), pCount(tFrom.pCount) { tFrom.p = nullptr; tFrom.pCount = nullptr; }
};
struct Vec3_1404CBAE0
{
    float x;
    float y;
    float z;
};
struct Entry_1404CBAE0
{
    Handle_1404CBAE0 tHandle;   // 0x00
    Vec3_1404CBAE0 tValue10;   // 0x10
    Vec3_1404CBAE0 tValue1C;   // 0x1C
};
struct Array_1404CBAE0
{
    Entry_1404CBAE0* pData;   // 0x00
    U64 nSize;   // 0x08
    U64 nCapacity : 63;   // 0x10
    U64 bNotOwned : 1;
};

// Moves the array in: takes the storage when it is owned, otherwise moves each entry into storage of our own.
// 0x00000001404CBAE0
void sub_00000001404CBAE0(Array_1404CBAE0* pThis, Array_1404CBAE0* pFrom)
{
    if (!pFrom->bNotOwned)
    {
        pThis->pData = pFrom->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = pFrom->nSize;
        pThis->nCapacity = pFrom->nCapacity;
        pFrom->pData = nullptr;
        pFrom->nCapacity = 0;
        pFrom->nSize = 0;
        return;
    }
    pThis->nSize = 0;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_pFirst { Entry_1404CBAE0* value; };
    Holder_pFirst t_pFirst;
    t_pFirst.value = pFrom->pData;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_pLast { Entry_1404CBAE0* value; };
    Holder_pLast t_pLast;
    t_pLast.value = t_pFirst.value + pFrom->nSize;
    U64 nCount = t_pLast.value - t_pFirst.value;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_1404CBAE0* pAllocator = reinterpret_cast<Allocator_1404CBAE0*>(sub_0000000140B3AC60());
        auto pfnAllocate = pAllocator->pTable->Allocate;
        pThis->pData = static_cast<Entry_1404CBAE0*>(pfnAllocate(pAllocator, nCount * sizeof(Entry_1404CBAE0), 16));
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Entry_1404CBAE0* pOut = pThis->pData;
    for (; t_pFirst.value != t_pLast.value; ++t_pFirst.value, ++pOut)
    {
        new (pOut) Entry_1404CBAE0(static_cast<Entry_1404CBAE0&&>(*t_pFirst.value));
    }
    pThis->nSize = nCount;
}
