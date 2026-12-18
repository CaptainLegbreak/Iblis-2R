struct D2NpcTxt
{
    int nClassId;
    unsigned char fields[0x4C - 4];
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0xD38];
    const D2NpcTxt* pNpcs;
    unsigned long long nNpcs;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// 0x0000000140397160
const D2NpcTxt* DATATBLS_GetNpcTxtRecord(unsigned char nDataSet, int nClassId)
{
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const auto* pBegin = pTables->pNpcs;
    const auto* pEnd = pBegin + pTables->nNpcs;
    for (auto* pRow = pBegin; pRow != pEnd; ++pRow)
    {
        if (pRow->nClassId == nClassId)
            return pRow;
    }
    return nullptr;
}
