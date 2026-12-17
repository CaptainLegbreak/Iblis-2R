struct D2ItemCodeMap;
struct D2DataTablesStrc
{
    unsigned char pad0000[0x220];
    const D2ItemCodeMap* pItemCodeMap;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
int FindItemCodeIndex(const D2ItemCodeMap* pMap, unsigned int nCode, int nFlags); // 0x0000000140A12150

// 0x0000000140313EF0
int DATATBLS_GetItemIndexFromCode(unsigned int nDataSet, unsigned int nCode)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    return FindItemCodeIndex(pTables->pItemCodeMap, nCode, 0);
}
