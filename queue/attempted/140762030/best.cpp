union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
};

struct Entry_140762030
{
    int nIndex;                         // 0x000
    char pad004[0x10 - 0x04];
    __m128 vValue;                      // 0x010
    char pad020[0x198 - 0x20];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};

struct Table_140762030
{
    char pad000[0x5F8];
    Entry_140762030* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};

extern Table_140762030** g_00000001419966F8;   // 0x00000001419966F8
extern const __m128 g_0000000141659BE0;   // 0x0000000141659BE0

// Looks up a handle (table in the top 16 bits, generation in the next 16, index in the low 32) and returns the
// entry's vector, or the default vector when the handle is stale or out of range.
struct Handle_140762030
{
    unsigned int nIndex;
    unsigned short nGeneration;
    unsigned short nTable;
};

// 0x0000000140762030
__m128 sub_0000000140762030(Handle_140762030 hHandle)
{
    if (0x800 > hHandle.nTable)
    {
        Table_140762030* pTable = g_00000001419966F8[hHandle.nTable];
        if (pTable && hHandle.nIndex != 0xFFFFFFFF)
        {
            int nIndex = (int)hHandle.nIndex;
            if (nIndex >= 0 && nIndex < pTable->nCount
                                && pTable->pEntries[nIndex].nIndex == nIndex && hHandle.nGeneration == pTable->pEntries[nIndex].nGeneration)
                return pTable->pEntries[nIndex].vValue;
        }
    }
    return g_0000000141659BE0;
}
