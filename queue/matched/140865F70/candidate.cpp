// Grows the capacity of the sorted global table (by half, at least to the size asked for) and allocates the new storage.
struct Entry_140865FE0
{
    unsigned long long nKey;     // +0x00
    char pad08[0x70 - 0x8];
};

struct Table_140865FE0
{
    Entry_140865FE0* pEntries;   // +0x00
    unsigned long long nCount;   // +0x08
    unsigned long long nCapacity : 63;   // +0x10
    unsigned long long bNotOwned : 1;
};

extern Table_140865FE0 g_0000000141D5F7B0;   // 0x0000000141D5F7B0

struct Allocator_140865F70;
typedef void* (*AllocFn_140865F70)(Allocator_140865F70* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140865F70
{
    void* pfnSlot0;
    AllocFn_140865F70 pfnAlloc;   // 0x08
};
struct Allocator_140865F70
{
    AllocatorVtbl_140865F70* pVtbl;
};
Allocator_140865F70* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

// 0x0000000140865F70
void* sub_0000000140865F70(void* pThis, unsigned long long nMin)
{
    Table_140865FE0* pTable = &g_0000000141D5F7B0;
    unsigned long long nNew = pTable->nCapacity / 2 + pTable->nCapacity;
    if (nNew < nMin) nNew = nMin;
    pTable->nCapacity = nNew;
    Allocator_140865F70* pAllocator = sub_0000000140B3AC60();
    AllocFn_140865F70 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    return pfnAlloc(pAllocator, nNew * sizeof(Entry_140865FE0), 0x10);
}
