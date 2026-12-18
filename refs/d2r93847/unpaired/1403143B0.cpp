struct D2RunesTxt;
struct D2RunesTable {
    const D2RunesTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x1860];
    D2RunesTable tRunes;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x00000001403143B0
const D2RunesTable* DATATBLS_GetRunesTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tRunes;
}
