// Grows the capacity of the sorted global table (by half, at least to the size asked for) and allocates the new storage.
struct Entry_1408D74E0
{
    unsigned long long nKey;     // +0x00
    char pad08[0x70 - 0x8];
};

struct Table_1408D74E0
{
    Entry_1408D74E0* pEntries;   // +0x00
    unsigned long long nCount;   // +0x08
    unsigned long long nCapacity : 63;   // +0x10
    unsigned long long bNotOwned : 1;
};

extern Table_1408D74E0 g_0000000141E4EA60;   // 0x0000000141E4EA60

struct Allocator_1408D7470;
typedef void* (*AllocFn_1408D7470)(Allocator_1408D7470* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1408D7470
{
    void* pfnSlot0;
    AllocFn_1408D7470 pfnAlloc;   // 0x08
};
struct Allocator_1408D7470
{
    AllocatorVtbl_1408D7470* pVtbl;
};
Allocator_1408D7470* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

// 0x00000001408D7470
void* sub_00000001408D7470(void* pThis, unsigned long long nMin)
{
    Table_1408D74E0* pTable = &g_0000000141E4EA60;
    unsigned long long nNew = pTable->nCapacity / 2 + pTable->nCapacity;
    if (nNew < nMin) nNew = nMin;
    pTable->nCapacity = nNew;
    Allocator_1408D7470* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1408D7470 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    return pfnAlloc(pAllocator, nNew * sizeof(Entry_1408D74E0), 0x10);
}
