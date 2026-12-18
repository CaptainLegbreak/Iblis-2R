struct D2HirelingTxt
{
    unsigned short wVersion;
    unsigned char pad0002[0xE];
    int dwDifficulty;
    int dwSeller;
    unsigned char pad0018[0x150 - 0x18];
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x520];
    const D2HirelingTxt* pHirelings;
    unsigned long long nHirelings;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140396800
const D2HirelingTxt* DATATBLS_GetHirelingTxtBySeller(unsigned char nDataSet, int bExpansion, int nSeller, int nDifficulty)
{
    const unsigned short wVersion = bExpansion ? 100 : 0;
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const int nTableDifficulty = nDifficulty + 1;
    const auto* pBegin = pTables->pHirelings;
    const auto* pEnd = pBegin + pTables->nHirelings;
    for (auto* pRow = pBegin; pRow != pEnd; ++pRow)
    {
        if (pRow->dwSeller == nSeller && pRow->dwDifficulty == nTableDifficulty && pRow->wVersion == wVersion)
            return pRow;
    }
    return nullptr;
}
