struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

struct Item_1405D8FA0;
void sub_0000000140904960(Item_1405D8FA0* pItem);   // 0x0000000140904960

static inline void FreeMemory_1405D8FA0(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

// An array of owned items.
struct ItemArray_1405D8FA0
{
    void* unk0x00;
    Item_1405D8FA0** ppItems;               // 0x08
    int nCapacity;                          // 0x10
    int nCount;                             // 0x14
};

// Destroys the items, frees them and the array's storage and leaves it empty.
// 0x00000001405D8FA0
void sub_00000001405D8FA0(ItemArray_1405D8FA0* pThis)
{
    const int nCount = pThis->nCount;
    for (int i = 0; i < nCount; ++i)
    {
        if (pThis->ppItems[i])
        {
            sub_0000000140904960(pThis->ppItems[i]);
            FreeMemory_1405D8FA0(pThis->ppItems[i]);
            pThis->ppItems[i] = nullptr;
        }
    }
    FreeMemory_1405D8FA0(pThis->ppItems);
    pThis->ppItems = nullptr;
    pThis->nCapacity = 0;
    pThis->nCount = 0;
}
