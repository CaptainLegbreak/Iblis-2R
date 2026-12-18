struct D2RareAffixTxt;
struct D2RareAffixTable {
    const D2RareAffixTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x1618];
    D2RareAffixTable tRareAffix;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140314390
const D2RareAffixTable* DATATBLS_GetRareAffixTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tRareAffix;
}
