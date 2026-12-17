struct D2MissilesTxt { unsigned char fields[0x1CC]; };
struct D2MissilesTable
{
    const D2MissilesTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1120];
    D2MissilesTable tMissiles;
};
struct D2MissilesIndexAssert
{
    const unsigned long long* pIndex;
    const D2MissilesTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertMissilesIndex(const D2MissilesIndexAssert* pCheck, ...); // 0x0000000140096DC0
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140166040
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId < 0 || static_cast<unsigned long long>(nId) >= pTables->tMissiles.nCount)
        return nullptr;
    const auto* pTable = &pTables->tMissiles;
    const unsigned long long nIndex = nId;
    if (nIndex >= pTable->nCount)
    {
        const D2MissilesIndexAssert tCheck{&nIndex, pTable};
        if (AssertMissilesIndex(&tCheck))
            __debugbreak();
    }
    return &pTable->pRows[nIndex];
}
