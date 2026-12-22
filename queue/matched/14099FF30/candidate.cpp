static void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

static long long g_0000000141E527B8;   // 0x0000000141E527B8

struct Capacity_14099FF30
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};

typedef void* (*AllocateFunc_14099FF30)(void* pAllocator, unsigned long long nSize, unsigned long long nAlignment);

// Grows the global table's capacity by half (at least to nMinimum) and allocates storage for that many 0x150-byte
// entries; returns null when the size is zero.
// 0x000000014099FF30
void* sub_000000014099FF30(void* pTable, unsigned long long nMinimum)
{
    Capacity_14099FF30* pCapacity = (Capacity_14099FF30*)&g_0000000141E527B8;
    unsigned long long nCapacity = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pCapacity->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 0x150;
    if (!nSize)
        return 0;
    return ((AllocateFunc_14099FF30)g_0000000141D0CEA0[1])(&g_0000000141D0CEA0, nSize, 16);
}
