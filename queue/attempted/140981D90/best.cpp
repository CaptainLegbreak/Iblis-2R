extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

extern long long g_0000000141E4F8C0;   // 0x0000000141E4F8C0

struct Capacity_140981D90
{
    unsigned long long nCapacity : 63;
    unsigned long long bFlag : 1;
};

typedef void* (*AllocateFunc_140981D90)(void* pAllocator, unsigned long long nSize, unsigned long long nAlignment);

// Grows the global table's capacity by half (at least to nMinimum) and allocates storage for that many 16-byte
// entries; returns null when the size is zero.
// 0x0000000140981D90
void* sub_0000000140981D90(void* pTable, unsigned long long nMinimum)
{
    Capacity_140981D90* pCapacity = (Capacity_140981D90*)&g_0000000141E4F8C0;
    unsigned long long nCapacity = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pCapacity->nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 16;
    if (!nSize)
        return 0;
    return ((AllocateFunc_140981D90)g_0000000141D0CEA0[1])(&g_0000000141D0CEA0, nSize, 8);
}
