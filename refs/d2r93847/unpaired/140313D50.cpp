struct D2GemsTxt;
struct D2GemsTable {
    const D2GemsTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x1658];
    D2GemsTable tGems;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140313D50
const D2GemsTable* DATATBLS_GetGemsTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tGems;
}
