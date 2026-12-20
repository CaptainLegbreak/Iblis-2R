struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D540)(void* pMemory);
extern FreeHook_14076D540 g_0000000141EF86A0;   // 0x0000000141EF86A0

static inline void FreeMemory_1407917C0(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

struct Entry_1407917C0
{
    void* pMemory;                          // 0x00
    void* p08;                              // 0x08
};

struct Array_1407917C0
{
    Entry_1407917C0* pEntries;              // 0x00
    int nCount;                             // 0x08
};

// Frees each entry's block, then the entry array itself.
// 0x00000001407917C0
void sub_00000001407917C0(Array_1407917C0* pArray)
{
    for (int i = 0; i < pArray->nCount; ++i)
        FreeMemory_1407917C0(pArray->pEntries[i].pMemory);
    FreeMemory_1407917C0(pArray->pEntries);
    pArray->pEntries = nullptr;
}
