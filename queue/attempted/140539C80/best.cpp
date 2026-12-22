extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
using U64 = unsigned long long;
struct IAllocator_415AEB00 { virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140539C80;
struct AllocatorTable_140539C80 { void* pSlot0; void* (*Allocate)(Allocator_140539C80*, U64, U64); };
struct Allocator_140539C80 { AllocatorTable_140539C80* pTable; };

// A pointer pair, such as an object and its count block, that is handed over on move.
struct Handle_140539C80
{
    void* p;
    void* pCount;
    Handle_140539C80(Handle_140539C80&& tFrom) : p(tFrom.p), pCount(tFrom.pCount) { tFrom.p = nullptr; tFrom.pCount = nullptr; }
};
struct Vec3_140539C80
{
    float x;
    float y;
    float z;
};
struct Entry_140539C80
{
    Handle_140539C80 tHandle;   // 0x00
    Vec3_140539C80 tValue10;   // 0x10
    float f1C;   // 0x1C
    float f20;   // 0x20
};
struct Array_140539C80
{
    Entry_140539C80* pData;   // 0x00
    U64 nSize;   // 0x08
    U64 nCapacity : 63;   // 0x10
    U64 bNotOwned : 1;
};

// Moves the array in: takes the storage when it is owned, otherwise moves each entry into storage of our own.
// 0x0000000140539C80
void sub_0000000140539C80(Array_140539C80* pThis, Array_140539C80* pFrom)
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
    struct Holder_pFirst { Entry_140539C80* value; };
    Holder_pFirst t_pFirst;
    t_pFirst.value = pFrom->pData;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_pLast { Entry_140539C80* value; };
    Holder_pLast t_pLast;
    t_pLast.value = t_pFirst.value + pFrom->nSize;
    U64 nCount = t_pLast.value - t_pFirst.value;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_140539C80* pAllocator = reinterpret_cast<Allocator_140539C80*>(sub_0000000140BB4BD0());
        auto pfnAllocate = pAllocator->pTable->Allocate;
        pThis->pData = static_cast<Entry_140539C80*>(pfnAllocate(pAllocator, nCount * sizeof(Entry_140539C80), 16));
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    Entry_140539C80* pOut = pThis->pData;
    for (; t_pFirst.value != t_pLast.value; ++t_pFirst.value, ++pOut)
    {
        new (pOut) Entry_140539C80(static_cast<Entry_140539C80&&>(*t_pFirst.value));
    }
    pThis->nSize = nCount;
}
