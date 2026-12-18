struct D2ItemsTxt
{
    unsigned char fields[0x1C0];
};
struct D2ItemCodeMap;
struct D2ItemsTable
{
    const D2ItemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x220];
    const D2ItemCodeMap* pItemCodeMap;
    unsigned char pad0228[0x15A0 - 0x228];
    D2ItemsTable tItems;
};
struct D2ItemsIndexAssert
{
    const unsigned long long* pIndex;
    const D2ItemsTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
int FindItemCodeIndex(const D2ItemCodeMap* pMap, unsigned int nCode, int nFlags); // 0x0000000140A12150
bool AssertItemsIndex(const D2ItemsIndexAssert* pCheck, ...); // 0x0000000140310150
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140314070
const D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned int nDataSet, unsigned int nCode, int* pItemId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const int nItemId = FindItemCodeIndex(pTables->pItemCodeMap, nCode, 0);
    if (nItemId < 0)
    {
        *pItemId = 0;
        return nullptr;
    }
    *pItemId = nItemId;
    const auto* pItems = &pTables->tItems;
    const unsigned long long nIndex = nItemId;
    if (nIndex >= pItems->nCount)
    {
        const D2ItemsIndexAssert tCheck{&nIndex, pItems};
        if (AssertItemsIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
