struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D490)(void* pMemory);
extern FreeHook_14076D490 g_0000000141EF86A0;   // 0x0000000141EF86A0

struct Item_140648950;
void sub_0000000140977630(Item_140648950* pItem);   // 0x0000000140977630

static inline void FreeMemory_140648950(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

// An array of owned items.
struct ItemArray_140648950
{
    void* unk0x00;
    Item_140648950** ppItems;               // 0x08
    int nCapacity;                          // 0x10
    int nCount;                             // 0x14
};

// Destroys the items, frees them and the array's storage and leaves it empty.
// 0x0000000140648950
void sub_0000000140648950(ItemArray_140648950* pThis)
{
    const int nCount = pThis->nCount;
    for (int i = 0; i < nCount; ++i)
    {
        if (pThis->ppItems[i])
        {
            sub_0000000140977630(pThis->ppItems[i]);
            FreeMemory_140648950(pThis->ppItems[i]);
            pThis->ppItems[i] = nullptr;
        }
    }
    FreeMemory_140648950(pThis->ppItems);
    pThis->ppItems = nullptr;
    pThis->nCapacity = 0;
    pThis->nCount = 0;
}
