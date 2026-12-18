struct D2LowQualityItemsTxt
{
    unsigned char fields[0x22];
};
struct D2LowQualityItemsTable
{
    const D2LowQualityItemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1688];
    D2LowQualityItemsTable tItems;
};
struct D2LowQualityIndexAssert
{
    const unsigned long long* pIndex;
    const D2LowQualityItemsTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertLowQualityIndex(const D2LowQualityIndexAssert* pCheck, ...); // 0x000000014030FEC0
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403141C0
const D2LowQualityItemsTxt* DATATBLS_GetLowQualityItemsTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId == -1 || static_cast<unsigned long long>(nId) >= pTables->tItems.nCount)
        return nullptr;
    const auto* pItems = &pTables->tItems;
    const unsigned long long nIndex = nId;
    if (nIndex >= pItems->nCount)
    {
        const D2LowQualityIndexAssert tCheck{&nIndex, pItems};
        if (AssertLowQualityIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
