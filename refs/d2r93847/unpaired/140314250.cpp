struct D2MagicAffixTxt
{
    unsigned char fields[0x8C];
};
struct D2MagicAffixTable
{
    const D2MagicAffixTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x15E8];
    D2MagicAffixTable tItems;
};
struct D2MagicAffixIndexAssert
{
    const unsigned long long* pIndex;
    const D2MagicAffixTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertMagicAffixIndex(const D2MagicAffixIndexAssert* pCheck, ...); // 0x0000000140310A90
bool AssertMagicAffixTable(const bool* pResult, ...); // 0x0000000140311400
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140314250
const D2MagicAffixTxt* DATATBLS_GetMagicAffixTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (!pTables->tItems.nCount)
    {
        const bool bValid = false;
        if (AssertMagicAffixTable(&bValid))
            __debugbreak();
    }
    if (nId <= 0 || static_cast<unsigned long long>(nId) > pTables->tItems.nCount)
        return nullptr;
    const auto* pItems = &pTables->tItems;
    const unsigned long long nIndex = nId - 1;
    if (nIndex >= pItems->nCount)
    {
        const D2MagicAffixIndexAssert tCheck{&nIndex, pItems};
        if (AssertMagicAffixIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
