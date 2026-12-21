// Grows a global ring buffer of entry pointers: doubles the capacity (starting at 8) until it can take one more entry,
// copies the live entries from the read position to the front of the new block, clears the rest, frees the old block
// and keeps only the sub-slot bits of the read offset.
#include <string.h>

struct Entry_1407D19D0;
struct IAllocator_415AEB00;
typedef void* (*AllocFn_1407D18B0)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1407D18B0
{
    void* pfnSlot0;
    AllocFn_1407D18B0 pfnAlloc;         // 0x08
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1407D18B0* pVtbl;
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is the tree's interface; its slots are called through a table so the alloc slot is read into a register first

extern Entry_1407D19D0** g_0000000141E2A190;   // 0x0000000141E2A190
extern unsigned long long g_0000000141E2A198;   // 0x0000000141E2A198
extern unsigned long long g_0000000141E2A1A0;   // 0x0000000141E2A1A0

// 0x00000001407D18B0
void sub_00000001407D18B0()
{
    unsigned long long nNewCapacity = 8;
    if (g_0000000141E2A198)
        nNewCapacity = g_0000000141E2A198;
    while (nNewCapacity < g_0000000141E2A198 + 1)
        nNewCapacity *= 2;

    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1407D18B0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_1407D19D0** ppNew = (Entry_1407D19D0**)pfnAlloc(pAllocator, nNewCapacity * sizeof(Entry_1407D19D0*), 0x10);

    unsigned long long nHead = (g_0000000141E2A1A0 >> 3) & (g_0000000141E2A198 - 1);
    memcpy(ppNew, g_0000000141E2A190 + nHead, (g_0000000141E2A198 - nHead) * sizeof(Entry_1407D19D0*));
    memcpy(ppNew + (g_0000000141E2A198 - nHead), g_0000000141E2A190, nHead * sizeof(Entry_1407D19D0*));
    memset(ppNew + g_0000000141E2A198, 0, (nNewCapacity - g_0000000141E2A198) * sizeof(Entry_1407D19D0*));

    Entry_1407D19D0** ppOld = g_0000000141E2A190;
    IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
    pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, ppOld);

    g_0000000141E2A1A0 &= 7;
    g_0000000141E2A198 = nNewCapacity;
    g_0000000141E2A190 = ppNew;
}
