struct IAllocator_1409D7150;
typedef void (*FreeFn_1409D7150)(IAllocator_1409D7150* pAllocator, void* pMemory);

// A C-style allocator: its functions live in the struct itself.
struct IAllocator_1409D7150
{
    void* pfnAlloc;                     // 0x00
    void* pfnRealloc;                   // 0x08
    FreeFn_1409D7150 pfnFree;           // 0x10
};

struct Item_1409D7150;
typedef void (*Destructor_1409D7150)(Item_1409D7150* pItem);

struct Type_1409D7150
{
    char _unk0x00[0x10];
    Destructor_1409D7150 pfnDestroy;    // 0x10
};

struct Pool_1409D7150
{
    char _unk0x00[0x98];
    IAllocator_1409D7150* pAllocator;   // 0x98
};

struct Item_1409D7150
{
    Pool_1409D7150* pPool;              // 0x00
    char _unk0x08[0x8];
    Type_1409D7150* pType;              // 0x10
};

struct List_1409D7150
{
    char _unk0x00[0x38];
    int nCount;                         // 0x38
    char _unk0x3C[0x4];
    Item_1409D7150** ppItems;           // 0x40
};

// Destroys every item (through its type) and returns it to its pool, then frees the item array.
// 0x00000001409D7150
void sub_00000001409D7150(List_1409D7150* pList, IAllocator_1409D7150* pAllocator)
{
    if (!pList)
        return;
    for (int i = 0; i < pList->nCount; ++i)
    {
        Item_1409D7150* pItem = pList->ppItems[i];
        IAllocator_1409D7150* pItemAllocator = pItem->pPool->pAllocator;
        if (Destructor_1409D7150 pfnDestroy = pItem->pType->pfnDestroy)
            pfnDestroy(pItem);
        pItemAllocator->pfnFree(pItemAllocator, pItem);
        pList->ppItems[i] = nullptr;
    }
    if (pList->ppItems)
        pAllocator->pfnFree(pAllocator, pList->ppItems);
    pList->ppItems = nullptr;
    pList->nCount = 0;
}
