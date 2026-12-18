struct D2MonStatsTxt
{
    unsigned char pad0000[0x48];
    short wMonSound;
    unsigned char pad004A[0x85 - 0x4A];
    unsigned char nMaxChainId;
    unsigned char nChainId;
    unsigned char pad0087[0x1FC - 0x87];
};
struct D2MonSoundsTxt { unsigned char fields[0x94]; };
struct D2MonStatsTable
{
    const D2MonStatsTxt* pRows;
    unsigned long long nCount;
};
struct D2MonSoundsTable
{
    const D2MonSoundsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0xF58];
    D2MonStatsTable tMonStats;
    unsigned char pad0F68[0x10];
    D2MonSoundsTable tMonSounds;
};
struct D2MonStatsIndexAssert
{
    const unsigned long long* pIndex;
    const D2MonStatsTable* pTable;
};
struct D2MonSoundsIndexAssert
{
    const unsigned long long* pIndex;
    const D2MonSoundsTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertMonStatsIndex(const D2MonStatsIndexAssert* pCheck, ...); // 0x0000000140096C60
bool AssertMonSoundsIndex(const D2MonSoundsIndexAssert* pCheck, ...); // 0x00000001403937E0
const D2MonStatsTxt* IndexMonStats(const D2MonStatsTable* pTable, unsigned long long nIndex); // 0x000000014029A090
const D2MonSoundsTxt* IndexMonSounds(const D2MonSoundsTable* pTable, unsigned long long nIndex); // 0x0000000140392AC0
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140396C30
int DATATBLS_GetMonsterChainInfo(unsigned int nDataSet, int nId, int* pMaxChainId, int* pChainId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId >= 0 && static_cast<unsigned long long>(nId) < pTables->tMonStats.nCount)
    {
        if (pMaxChainId)
            *pMaxChainId = IndexMonStats(&pTables->tMonStats, nId)->nMaxChainId;
        if (pChainId)
            *pChainId = IndexMonStats(&pTables->tMonStats, nId)->nChainId;
        const auto* pTable = &pTables->tMonStats;
        const unsigned long long nIndex = nId;
        if (nIndex >= pTable->nCount)
        {
            const D2MonStatsIndexAssert tCheck{&nIndex, pTable};
            if (AssertMonStatsIndex(&tCheck))
                __debugbreak();
        }
        return pTable->pRows[nIndex].nChainId;
    }
    if (pMaxChainId)
        *pMaxChainId = 0;
    if (pChainId)
        *pChainId = 0;
    return 0;
}
