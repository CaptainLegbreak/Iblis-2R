struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
// Block size to size class.
extern unsigned char g_0000000141D3A4F0[];   // 0x0000000141D3A4F0

static inline void FreeMemory_140723DD0(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Block_140723DD0
{
    Block_140723DD0* pNext;
};

// A small-block allocator: blocks up to 0x500 bytes go back on the free list of their size class.
struct BlockAllocator_140723DD0
{
    char pad0[0x10];
    Block_140723DD0* apFreeLists[1];        // 0x10

    void Free(void* pMemory, int nSize)
    {
        if (nSize == 0)
            return;
        if (nSize > 0x500)
        {
            FreeMemory_140723DD0(pMemory);
            return;
        }
        int nIndex = g_0000000141D3A4F0[nSize];
        Block_140723DD0* pBlock = (Block_140723DD0*)pMemory;
        pBlock->pNext = apFreeLists[nIndex];
        apFreeLists[nIndex] = pBlock;
    }
};

struct Owner_140723DD0
{
    char pad0[0x34];
    int nCount;                             // 0x34
    void* pItems;                           // 0x38 (32-byte items)
};

// Gives the item array back to the block allocator and clears the pointer.
// 0x0000000140723DD0
void sub_0000000140723DD0(Owner_140723DD0* pThis, BlockAllocator_140723DD0* pAllocator)
{
    pAllocator->Free(pThis->pItems, pThis->nCount * 32);
    pThis->pItems = nullptr;
}
