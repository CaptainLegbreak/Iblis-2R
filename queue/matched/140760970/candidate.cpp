// Grows a global ring buffer of entry pointers: doubles the capacity (starting at 8) until it can take one more entry,
// copies the live entries from the read position to the front of the new block, clears the rest, frees the old block
// and keeps only the sub-slot bits of the read offset.
#include <string.h>

struct Entry_140760A90;
struct IAllocator_415AEB00;
typedef void* (*AllocFn_140760970)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140760970
{
    void* pfnSlot0;
    AllocFn_140760970 pfnAlloc;         // 0x08
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140760970* pVtbl;
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is the tree's interface; its slots are called through a table so the alloc slot is read into a register first

extern Entry_140760A90** g_0000000141D3AEE0;   // 0x0000000141D3AEE0
extern unsigned long long g_0000000141D3AEE8;   // 0x0000000141D3AEE8
extern unsigned long long g_0000000141D3AEF0;   // 0x0000000141D3AEF0

// 0x0000000140760970
void sub_0000000140760970()
{
    unsigned long long nNewCapacity = 8;
    if (g_0000000141D3AEE8)
        nNewCapacity = g_0000000141D3AEE8;
    while (nNewCapacity < g_0000000141D3AEE8 + 1)
        nNewCapacity *= 2;

    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_140760970 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_140760A90** ppNew = (Entry_140760A90**)pfnAlloc(pAllocator, nNewCapacity * sizeof(Entry_140760A90*), 0x10);

    unsigned long long nHead = (g_0000000141D3AEF0 >> 3) & (g_0000000141D3AEE8 - 1);
    memcpy(ppNew, g_0000000141D3AEE0 + nHead, (g_0000000141D3AEE8 - nHead) * sizeof(Entry_140760A90*));
    memcpy(ppNew + (g_0000000141D3AEE8 - nHead), g_0000000141D3AEE0, nHead * sizeof(Entry_140760A90*));
    memset(ppNew + g_0000000141D3AEE8, 0, (nNewCapacity - g_0000000141D3AEE8) * sizeof(Entry_140760A90*));

    Entry_140760A90** ppOld = g_0000000141D3AEE0;
    IAllocator_415AEB00* pFreeAllocator = sub_0000000140B3AC60();
    pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, ppOld);

    g_0000000141D3AEF0 &= 7;
    g_0000000141D3AEE8 = nNewCapacity;
    g_0000000141D3AEE0 = ppNew;
}
