struct D2QualityItemsTxt;
struct D2QualityItemsTable {
    const D2QualityItemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x1640];
    D2QualityItemsTable tQualityItems;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140313DE0
const D2QualityItemsTable* DATATBLS_GetQualityItemsTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tQualityItems;
}
