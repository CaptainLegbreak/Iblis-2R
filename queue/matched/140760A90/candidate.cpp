struct IAllocator_415AEB00;
struct IAllocator_415AEB00_VTable
{
    void* Slot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    IAllocator_415AEB00_VTable* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140760A90
{
    char _unk0x00[0x38];
};

extern Entry_140760A90** g_0000000141D3AEE0;   // 0x0000000141D3AEE0
extern unsigned long long g_0000000141D3AEE8;   // 0x0000000141D3AEE8

static inline void* AllocBlock()
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, 0x1C0, 0x10);
}

// 0x0000000140760A90
Entry_140760A90* sub_0000000140760A90(void* pThis, unsigned long long nIndex)
{
    unsigned long long nBlock = (nIndex >> 3) & (g_0000000141D3AEE8 - 1);
    if (!g_0000000141D3AEE0[nBlock])
        g_0000000141D3AEE0[nBlock] = (Entry_140760A90*)AllocBlock();
    return &g_0000000141D3AEE0[nBlock][nIndex & 7];
}
