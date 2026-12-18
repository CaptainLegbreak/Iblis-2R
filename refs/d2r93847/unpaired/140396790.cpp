struct D2HirelingTxt
{
    unsigned short wVersion;
    unsigned char pad0002[0x14C - 2];
    unsigned short wNameFirst;
    unsigned short wNameLast;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x520];
    const D2HirelingTxt* pHirelings;
    unsigned long long nHirelings;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140396790
const D2HirelingTxt* DATATBLS_GetHirelingTxtByNameId(unsigned char nDataSet, int bExpansion, unsigned short wNameId)
{
    const unsigned short wVersion = bExpansion ? 100 : 0;
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const auto* pBegin = pTables->pHirelings;
    const auto* pEnd = pBegin + pTables->nHirelings;
    for (auto* pRow = pBegin; pRow != pEnd; ++pRow)
    {
        if (pRow->wNameFirst <= wNameId && pRow->wNameLast >= wNameId && pRow->wVersion == wVersion)
            return pRow;
    }
    return nullptr;
}
