struct Context_1409D70E0
{
    void* pUser;                                                        // 0x00
    void* (*pfnAlloc)(Context_1409D70E0* pContext, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Context_1409D70E0* pContext, void* pMemory);       // 0x10
};

struct Item_1409D70E0
{
    char aPad00[0x10];
    void (*pfnCleanup)(Item_1409D70E0* pItem);   // 0x10
    char aPad18[0x20];
    void* pBuffer;                               // 0x38
};

struct Class_1409D70E0
{
    char aPad00[0x60];
    void (*pfnDestroy)(Item_1409D70E0* pItem);   // 0x60
};

struct Owner_1409D70E0
{
    char aPad00[0x18];
    Class_1409D70E0* pClass;   // 0x18
};

// Runs the item's own cleanup and its class's destroy hook, then frees its buffer and the item through the context.
// 0x00000001409D70E0
void sub_00000001409D70E0(Context_1409D70E0* pContext, Item_1409D70E0* pItem, Owner_1409D70E0* pOwner)
{
    if (pItem->pfnCleanup)
        pItem->pfnCleanup(pItem);
    if (pOwner->pClass->pfnDestroy)
        pOwner->pClass->pfnDestroy(pItem);
    if (pItem->pBuffer)
        pContext->pfnFree(pContext, pItem->pBuffer);
    pItem->pBuffer = nullptr;
    pContext->pfnFree(pContext, pItem);
}
