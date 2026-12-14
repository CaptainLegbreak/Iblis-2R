struct IAllocator_415AEB00;
struct IAllocator_415AEB00_VTable
{
    void* Slot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    IAllocator_415AEB00_VTable* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1405194A0
{
    char _unk0x00[0x18];
};

struct Table_1405194A0
{
    Entry_1405194A0** ppBlocks;             // 0x00
    unsigned long long nBlocks;             // 0x08
};

static inline void* AllocBlock()
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, 0xC0, 0x10);
}

// Returns the entry for nIndex, allocating its block of eight on first use.
// 0x00000001405194A0
Entry_1405194A0* sub_00000001405194A0(Table_1405194A0* pTable, unsigned long long nIndex)
{
    unsigned long long nBlock = (nIndex >> 3) & (pTable->nBlocks - 1);
    if (!pTable->ppBlocks[nBlock])
        pTable->ppBlocks[nBlock] = (Entry_1405194A0*)AllocBlock();
    return &pTable->ppBlocks[nBlock][nIndex & 7];
}
