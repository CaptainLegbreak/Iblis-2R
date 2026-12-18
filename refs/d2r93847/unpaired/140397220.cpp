struct D2SuperUniquesTxt { unsigned char fields[0x3C]; };
struct D2SuperUniquesTable
{
    const D2SuperUniquesTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1078];
    D2SuperUniquesTable tSuperUniques;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
void __debugbreak();
#pragma intrinsic(__debugbreak)
struct D2SuperUniqueIndexAssert
{
    const unsigned long long* pIndex;
    const D2SuperUniquesTable* pTable;
};
bool AssertSuperUniqueIndex(const D2SuperUniqueIndexAssert* pCheck, ...); // 0x00000001403935A0

// 0x0000000140397220
const D2SuperUniquesTxt* DATATBLS_GetSuperUniquesTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (static_cast<unsigned long long>(nId) >= pTables->tSuperUniques.nCount)
        return nullptr;
    const auto* pSuperUniques = &pTables->tSuperUniques;
    const unsigned long long nIndex = nId;
    if (nIndex >= pSuperUniques->nCount)
    {
        const D2SuperUniqueIndexAssert tCheck{&nIndex, pSuperUniques};
        if (AssertSuperUniqueIndex(&tCheck))
            __debugbreak();
    }
    return &pSuperUniques->pRows[nIndex];
}
