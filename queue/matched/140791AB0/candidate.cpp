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

inline void FreeMemory_140791AB0(void* pMemory)
{
    FreeHook_14076D490 pfnFree = g_0000000141EF86A0;
    if (pfnFree)
        pfnFree(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

// An array of owned blocks with its count, capacity and one more field.
struct PointerArray_140791AB0
{
    void** ppItems;                         // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

// Frees every block, then the array itself, and clears the whole record.
// 0x0000000140791AB0
void sub_0000000140791AB0(PointerArray_140791AB0* pArray)
{
    for (int i = 0; i < pArray->nCount; ++i)
        FreeMemory_140791AB0(pArray->ppItems[i]);
    FreeMemory_140791AB0(pArray->ppItems);
    pArray->ppItems = nullptr;
    pArray->nCount = 0;
    pArray->nCapacity = 0;
    pArray->p10 = nullptr;
    pArray->p18 = nullptr;
}
