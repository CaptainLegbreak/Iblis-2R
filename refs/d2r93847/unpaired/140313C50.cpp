struct D2BooksTxt
{
    unsigned char fields[0x20];
};
struct D2BooksTable
{
    const D2BooksTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1670];
    D2BooksTable tItems;
};
struct D2BooksIndexAssert
{
    const unsigned long long* pIndex;
    const D2BooksTable* pTable;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertBooksIndex(const D2BooksIndexAssert* pCheck, ...); // 0x0000000140310B30
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140313C50
const D2BooksTxt* DATATBLS_GetBooksTxtRecord(unsigned int nDataSet, int nId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    if (nId == -1 || static_cast<unsigned long long>(nId) >= pTables->tItems.nCount)
        return nullptr;
    const auto* pItems = &pTables->tItems;
    const unsigned long long nIndex = nId;
    if (nIndex >= pItems->nCount)
    {
        const D2BooksIndexAssert tCheck{&nIndex, pItems};
        if (AssertBooksIndex(&tCheck))
            __debugbreak();
    }
    return &pItems->pRows[nIndex];
}
