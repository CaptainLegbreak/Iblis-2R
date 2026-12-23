// Looks a code up in two ranged byte tables; 0 when it is in neither range.
struct sub_0000000140AE2490_Ranges
{
    char unk0x00[0x10];
    int nFirstLow;    // +0x10
    int nFirstHigh;   // +0x14
    int nSecondLow;   // +0x18
    int nSecondHigh;  // +0x1C
};

struct Config_140AE23C0;
extern Config_140AE23C0* const g_000000014170CE18;   // 0x000000014170CE18
extern const unsigned char* const g_000000014170CE28;   // 0x000000014170CE28
extern const unsigned char* const g_000000014170CE30;   // 0x000000014170CE30

// 0x0000000140AE2490
int sub_0000000140AE2490(void* pThis, int nCode)
{
    const sub_0000000140AE2490_Ranges* pRanges = (*(const sub_0000000140AE2490_Ranges* const*)&g_000000014170CE18);
    if (pRanges->nFirstLow <= nCode && nCode < pRanges->nFirstHigh)
        return g_000000014170CE28[nCode - pRanges->nFirstLow];
    if (pRanges->nSecondLow <= nCode && nCode < pRanges->nSecondHigh)
        return g_000000014170CE30[nCode - pRanges->nSecondLow];
    return 0;
}
