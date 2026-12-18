struct D2BooksTxt;
struct D2BooksTable {
    const D2BooksTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x1670];
    D2BooksTable tBooks;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140313CC0
const D2BooksTable* DATATBLS_GetBooksTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tBooks;
}
