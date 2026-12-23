#include "D2Assert.h"

struct D2DifficultyLevelsTxt
{
    char p00[0x18];
    int dwAiCurseDivisor;                   // 0x18
    char p1C[0x68];
};
struct D2DataTables
{
    char p00[0x1518];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nDifficulty)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
    const int nIndex = nDifficulty > 0 ? nDifficulty : 0;
    const int nLast = pTables->nDifficultyLevelsTxtRecordCount - 1;
    return &pTables->pDifficultyLevelsTxt[nIndex < nLast ? nIndex : nLast];
}

// Shortens a curse's length by the difficulty's divisor.
// 0x000000014045AE70
int sub_000000014045AE70(unsigned char nVersion, unsigned char nDifficulty, int nLength)
{
    D2DifficultyLevelsTxt* pRecord = DATATBLS_GetDifficultyLevelsTxtRecord(nVersion, nDifficulty);
    if (!pRecord || !pRecord->dwAiCurseDivisor)
        return nLength;
    return nLength / pRecord->dwAiCurseDivisor;
}
