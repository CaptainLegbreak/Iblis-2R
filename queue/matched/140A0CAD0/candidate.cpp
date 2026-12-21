// Frees a table's storage through its owner's allocator (+0x98): both blocks of every 24-byte entry and the
// entry array, then every block of the pointer array and the array itself, clearing each pointer.
struct Allocator_140A0CAD0
{
    void* pUnk00;
    void* pUnk08;
    void (*pfnFree)(Allocator_140A0CAD0* pAllocator, void* pMemory);   // 0x10
};

struct Owner_140A0CAD0
{
    char unk0x00[0x98];
    Allocator_140A0CAD0* pAllocator;        // 0x98
};

struct Entry_140A0CAD0
{
    void* pUnk00;
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
};

struct Table_140A0CAD0
{
    unsigned int nEntries;                  // 0x00
    Entry_140A0CAD0* pEntries;              // 0x08
    unsigned int unk10;
    unsigned int nBlocks;                   // 0x14
    void** ppBlocks;                        // 0x18
};

#define SafeFree_140A0CAD0(pAllocator, p)          \
    do                                              \
    {                                               \
        if (p)                                      \
            (pAllocator)->pfnFree((pAllocator), p); \
        p = nullptr;                                \
    } while (0)

// 0x0000000140A0CAD0
void sub_0000000140A0CAD0(Owner_140A0CAD0* pOwner, Table_140A0CAD0* pTable)
{
    Allocator_140A0CAD0* pAllocator = pOwner->pAllocator;
    if (pTable->pEntries)
    {
        for (unsigned int i = 0; i < pTable->nEntries; ++i)
        {
            SafeFree_140A0CAD0(pAllocator, pTable->pEntries[i].pFirst);
            SafeFree_140A0CAD0(pAllocator, pTable->pEntries[i].pSecond);
        }
        SafeFree_140A0CAD0(pAllocator, pTable->pEntries);
    }
    if (pTable->ppBlocks)
    {
        for (unsigned int i = 0; i < pTable->nBlocks; ++i)
            SafeFree_140A0CAD0(pAllocator, pTable->ppBlocks[i]);
        SafeFree_140A0CAD0(pAllocator, pTable->ppBlocks);
    }
}
