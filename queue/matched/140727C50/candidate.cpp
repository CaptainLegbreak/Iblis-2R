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

static inline void FreeMemory_140727C50(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Entry_140727C50
{
    void* pMemory;                          // 0x00
    void* p08;                              // 0x08
};

struct Array_140727C50
{
    Entry_140727C50* pEntries;              // 0x00
    int nCount;                             // 0x08
};

// Frees each entry's block, then the entry array itself.
// 0x0000000140727C50
void sub_0000000140727C50(Array_140727C50* pArray)
{
    for (int i = 0; i < pArray->nCount; ++i)
        FreeMemory_140727C50(pArray->pEntries[i].pMemory);
    FreeMemory_140727C50(pArray->pEntries);
    pArray->pEntries = nullptr;
}
