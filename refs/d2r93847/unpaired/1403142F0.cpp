struct D2MagicAffixTxt;
struct D2MagicAffixTable {
    const D2MagicAffixTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc {
    unsigned char pad0000[0x15E8];
    D2MagicAffixTable tMagicAffix;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x00000001403142F0
const D2MagicAffixTable* DATATBLS_GetMagicAffixTable(unsigned char nDataSet)
{
    return &DATATBLS_GetDataTables(nDataSet)->tMagicAffix;
}
