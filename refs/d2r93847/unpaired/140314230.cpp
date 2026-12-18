struct D2LowQualityItemsTxt;
struct D2LowQualityItemsTable {
    const D2LowQualityItemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x1688];
    D2LowQualityItemsTable tLowQualityItems;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140314230
const D2LowQualityItemsTable* DATATBLS_GetLowQualityItemsTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tLowQualityItems;
}
