static void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

static long long g_0000000141D60610;   // 0x0000000141D60610

struct Capacity_14090F1F0
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};

typedef void* (*AllocateFunc_14090F1F0)(void* pAllocator, unsigned long long nSize, unsigned long long nAlignment);

// Grows the global table's capacity by half (at least to nMinimum) and allocates storage for that many 16-byte
// entries; returns null when the size is zero.
// 0x000000014090F1F0
void* sub_000000014090F1F0(void* pTable, unsigned long long nMinimum)
{
    Capacity_14090F1F0* pCapacity = (Capacity_14090F1F0*)&g_0000000141D60610;
    unsigned long long nCapacity = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pCapacity->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 16;
    if (!nSize)
        return 0;
    return ((AllocateFunc_14090F1F0)g_0000000141C1DCD0[1])(&g_0000000141C1DCD0, nSize, 8);
}
