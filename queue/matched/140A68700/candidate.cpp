// Looks a code up in two ranged byte tables; 0 when it is in neither range.
struct sub_0000000140A68700_Ranges
{
    char unk0x00[0x10];
    int nFirstLow;    // +0x10
    int nFirstHigh;   // +0x14
    int nSecondLow;   // +0x18
    int nSecondHigh;  // +0x1C
};

struct Config_140A68630;
extern Config_140A68630* const g_0000000141626E88;   // 0x0000000141626E88
extern const unsigned char* const g_0000000141626E98;   // 0x0000000141626E98
extern const unsigned char* const g_0000000141626EA0;   // 0x0000000141626EA0

// 0x0000000140A68700
int sub_0000000140A68700(void* pThis, int nCode)
{
    const sub_0000000140A68700_Ranges* pRanges = (*(const sub_0000000140A68700_Ranges* const*)&g_0000000141626E88);
    if (pRanges->nFirstLow <= nCode && nCode < pRanges->nFirstHigh)
        return g_0000000141626E98[nCode - pRanges->nFirstLow];
    if (pRanges->nSecondLow <= nCode && nCode < pRanges->nSecondHigh)
        return g_0000000141626EA0[nCode - pRanges->nSecondLow];
    return 0;
}
