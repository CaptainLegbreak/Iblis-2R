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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1407D19D0
{
    char _unk0x00[0x38];
};

extern Entry_1407D19D0** g_0000000141E2A190;   // 0x0000000141E2A190
extern unsigned long long g_0000000141E2A198;   // 0x0000000141E2A198

static inline void* AllocBlock()
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, 0x1C0, 0x10);
}

// 0x00000001407D19D0
Entry_1407D19D0* sub_00000001407D19D0(void* pThis, unsigned long long nIndex)
{
    unsigned long long nBlock = (nIndex >> 3) & (g_0000000141E2A198 - 1);
    if (!g_0000000141E2A190[nBlock])
        g_0000000141E2A190[nBlock] = (Entry_1407D19D0*)AllocBlock();
    return &g_0000000141E2A190[nBlock][nIndex & 7];
}
