static void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

static long long g_0000000141D63288;   // 0x0000000141D63288

struct Capacity_14092D280
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};

typedef void* (*AllocateFunc_14092D280)(void* pAllocator, unsigned long long nSize, unsigned long long nAlignment);

// Grows the global table's capacity by half (at least to nMinimum) and allocates storage for that many 0x150-byte
// entries; returns null when the size is zero.
// 0x000000014092D280
void* sub_000000014092D280(void* pTable, unsigned long long nMinimum)
{
    Capacity_14092D280* pCapacity = (Capacity_14092D280*)&g_0000000141D63288;
    unsigned long long nCapacity = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pCapacity->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 0x150;
    if (!nSize)
        return 0;
    return ((AllocateFunc_14092D280)g_0000000141C1DCD0[1])(&g_0000000141C1DCD0, nSize, 16);
}
