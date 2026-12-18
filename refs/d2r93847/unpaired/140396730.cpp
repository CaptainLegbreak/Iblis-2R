struct D2HirelingTxt
{
    unsigned short wVersion;
    unsigned char pad0002[6];
    int dwClass;
    unsigned char pad000C[0x150 - 0xC];
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x520];
    const D2HirelingTxt* pHirelings;
    unsigned long long nHirelings;
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140396730
const D2HirelingTxt* DATATBLS_GetHirelingTxtByClass(unsigned char nDataSet, int bExpansion, int nClassId)
{
    const unsigned short wVersion = bExpansion ? 100 : 0;
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const auto* pBegin = pTables->pHirelings;
    const auto* pEnd = pBegin + pTables->nHirelings;
    for (const auto* pRow = pBegin; pRow != pEnd; ++pRow)
    {
        if (pRow->dwClass == nClassId && pRow->wVersion == wVersion)
            return pRow;
    }
    return nullptr;
}
