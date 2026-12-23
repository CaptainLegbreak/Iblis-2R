struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D490)(void* pMemory);
extern FreeHook_14076D490 g_0000000141EF86A0;   // 0x0000000141EF86A0
// Block size to size class.
extern unsigned char g_0000000141E29770[];   // 0x0000000141E29770

static inline void FreeMemory_140791D30(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

struct Block_140791D30
{
    Block_140791D30* pNext;
};

// A small-block allocator: blocks up to 0x500 bytes go back on the free list of their size class.
struct BlockAllocator_140791D30
{
    char pad0[0x10];
    Block_140791D30* apFreeLists[1];        // 0x10

    void Free(void* pMemory, int nSize)
    {
        if (nSize == 0)
            return;
        if (nSize > 0x500)
        {
            FreeMemory_140791D30(pMemory);
            return;
        }
        int nIndex = g_0000000141E29770[nSize];
        Block_140791D30* pBlock = (Block_140791D30*)pMemory;
        pBlock->pNext = apFreeLists[nIndex];
        apFreeLists[nIndex] = pBlock;
    }
};

struct Owner_140791D30
{
    char pad0[0x34];
    int nCount;                             // 0x34
    void* pItems;                           // 0x38 (32-byte items)
};

// Gives the item array back to the block allocator and clears the pointer.
// 0x0000000140791D30
void sub_0000000140791D30(Owner_140791D30* pThis, BlockAllocator_140791D30* pAllocator)
{
    pAllocator->Free(pThis->pItems, pThis->nCount * 32);
    pThis->pItems = nullptr;
}
