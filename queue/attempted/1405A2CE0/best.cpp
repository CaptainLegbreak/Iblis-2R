#include <new>
using U64 = unsigned long long;
struct IAllocator_415AEB00 { virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1405A2CE0;
struct AllocatorTable_1405A2CE0 { void* pSlot0; void* (*Allocate)(Allocator_1405A2CE0*, U64, U64); };
struct Allocator_1405A2CE0 { AllocatorTable_1405A2CE0* pTable; };

// A pointer that is handed over on move.
struct Handle_1405A2CE0
{
    void* p;
    Handle_1405A2CE0(Handle_1405A2CE0&& tFrom) : p(tFrom.p) { tFrom.p = nullptr; }
};

struct Vec2_1405A2CE0
{
    float x;
    float y;
};

struct Entry_1405A2CE0
{
    U64 nValue00;   // 0x00
    Handle_1405A2CE0 tHandle;   // 0x08
    U64 nValue10;   // 0x10
    U64 nValue18;   // 0x18
    Vec2_1405A2CE0 tValue20;   // 0x20
    int nValue28;   // 0x28
    bool bValue2C;   // 0x2C
};

struct Array_1405A2CE0
{
    Entry_1405A2CE0* pData;   // 0x00
    U64 nSize;   // 0x08
    U64 nCapacity : 63;   // 0x10
    U64 bNotOwned : 1;
};

// Moves the array in: takes the storage when it is owned, otherwise moves each entry into storage of our own.
// 0x00000001405A2CE0
void sub_00000001405A2CE0(Array_1405A2CE0* pThis, Array_1405A2CE0* pFrom)
{
    if (!pFrom->bNotOwned)
    {
        pThis->pData = pFrom->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = pFrom->nSize;
        pThis->nCapacity = pFrom->nCapacity;
        pFrom->nCapacity = 0;
        pFrom->pData = nullptr;
        pFrom->nSize = 0;
        return;
    }
    pThis->nSize = 0;
    Entry_1405A2CE0* pFirst = pFrom->pData;
    Entry_1405A2CE0* pLast = pFirst + pFrom->nSize;
    U64 nCount = pLast - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_1405A2CE0* pAllocator = reinterpret_cast<Allocator_1405A2CE0*>(sub_0000000140BB4BD0());
        auto pfnAllocate = pAllocator->pTable->Allocate;
        pThis->pData = static_cast<Entry_1405A2CE0*>(pfnAllocate(pAllocator, nCount * sizeof(Entry_1405A2CE0), 16));
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Entry_1405A2CE0* pOut = pThis->pData;
    for (; pFirst != pLast; ++pFirst, ++pOut)
    {
        new (pOut) Entry_1405A2CE0(static_cast<Entry_1405A2CE0&&>(*pFirst));
    }
    pThis->nSize = nCount;
}
