struct D2RareAffixTxt
{
    unsigned char fields[0x48];
};
struct D2RareAffixTable
{
    const D2RareAffixTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1618];
    D2RareAffixTable tRareAffix;
};
struct D2RareAffixIndexAssert
{
    const unsigned long long* pIndex;
    const D2RareAffixTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertRareAffixIndex(const D2RareAffixIndexAssert* pCheck, ...); // 0x0000000140310D00
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140314310
const D2RareAffixTxt* DATATBLS_GetRareAffixTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId <= 0 || static_cast<unsigned long long>(nId) > pTables->tRareAffix.nCount)
        return nullptr;
    const auto* pItems = &pTables->tRareAffix;
    const unsigned long long nIndex = nId - 1;
    if (nIndex >= pItems->nCount)
    {
        const D2RareAffixIndexAssert tCheck{&nIndex, pItems};
        if (AssertRareAffixIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
