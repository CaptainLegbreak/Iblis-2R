struct D2QualityItemsTxt
{
    unsigned char fields[0x2C];
};
struct D2QualityItemsTable
{
    const D2QualityItemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1640];
    D2QualityItemsTable tItems;
};
struct D2QualityIndexAssert
{
    const unsigned long long* pIndex;
    const D2QualityItemsTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertQualityIndex(const D2QualityIndexAssert* pCheck, ...); // 0x000000014030FE90
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140313D70
const D2QualityItemsTxt* DATATBLS_GetQualityItemsTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId == -1 || static_cast<unsigned long long>(nId) >= pTables->tItems.nCount)
        return nullptr;
    const auto* pItems = &pTables->tItems;
    const unsigned long long nIndex = nId;
    if (nIndex >= pItems->nCount)
    {
        const D2QualityIndexAssert tCheck{&nIndex, pItems};
        if (AssertQualityIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
