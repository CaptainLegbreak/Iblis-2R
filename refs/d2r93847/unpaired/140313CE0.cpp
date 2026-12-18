struct D2GemsTxt
{
    unsigned char fields[0xC0];
};
struct D2GemsTable
{
    const D2GemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1658];
    D2GemsTable tItems;
};
struct D2GemsIndexAssert
{
    const unsigned long long* pIndex;
    const D2GemsTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertGemsIndex(const D2GemsIndexAssert* pCheck, ...); // 0x0000000140310880
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140313CE0
const D2GemsTxt* DATATBLS_GetGemsTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId == -1 || static_cast<unsigned long long>(nId) >= pTables->tItems.nCount)
        return nullptr;
    const auto* pItems = &pTables->tItems;
    const unsigned long long nIndex = nId;
    if (nIndex >= pItems->nCount)
    {
        const D2GemsIndexAssert tCheck{&nIndex, pItems};
        if (AssertGemsIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
