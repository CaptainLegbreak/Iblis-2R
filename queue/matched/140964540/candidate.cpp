struct IAllocator_140964540;
typedef void (*FreeFn_140964540)(IAllocator_140964540* pAllocator, void* pMemory);

// A C-style allocator: its functions live in the struct itself.
struct IAllocator_140964540
{
    void* pfnAlloc;                     // 0x00
    void* pfnRealloc;                   // 0x08
    FreeFn_140964540 pfnFree;           // 0x10
};

struct Item_140964540;
typedef void (*Destructor_140964540)(Item_140964540* pItem);

struct Type_140964540
{
    char _unk0x00[0x10];
    Destructor_140964540 pfnDestroy;    // 0x10
};

struct Pool_140964540
{
    char _unk0x00[0x98];
    IAllocator_140964540* pAllocator;   // 0x98
};

struct Item_140964540
{
    Pool_140964540* pPool;              // 0x00
    char _unk0x08[0x8];
    Type_140964540* pType;              // 0x10
};

struct List_140964540
{
    char _unk0x00[0x38];
    int nCount;                         // 0x38
    char _unk0x3C[0x4];
    Item_140964540** ppItems;           // 0x40
};

// Destroys every item (through its type) and returns it to its pool, then frees the item array.
// 0x0000000140964540
void sub_0000000140964540(List_140964540* pList, IAllocator_140964540* pAllocator)
{
    if (!pList)
        return;
    for (int i = 0; i < pList->nCount; ++i)
    {
        Item_140964540* pItem = pList->ppItems[i];
        IAllocator_140964540* pItemAllocator = pItem->pPool->pAllocator;
        if (Destructor_140964540 pfnDestroy = pItem->pType->pfnDestroy)
            pfnDestroy(pItem);
        pItemAllocator->pfnFree(pItemAllocator, pItem);
        pList->ppItems[i] = nullptr;
    }
    if (pList->ppItems)
        pAllocator->pfnFree(pAllocator, pList->ppItems);
    pList->ppItems = nullptr;
    pList->nCount = 0;
}
