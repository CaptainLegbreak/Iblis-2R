struct D2MonStatsTxt
{
    char pad[0x32];
    short nBaseId;                          // +0x32
};
struct D2UnitStrc
{
    char pad00[0x4];
    int dwClassId;                          // +0x04
    char pad08[0x1B5];
    unsigned char nDataSet;                 // +0x1BD
};
D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nVersion, int nMonsterId);   // 0x000000014006CAE0

// 93847: 0x00000001401A2D90 (no function here; every other marker is this build's)
int UNITS_GetBaseMonsterId(D2UnitStrc* pUnit)
{
    const int nMonsterId = pUnit->dwClassId;
    const D2MonStatsTxt* pRecord = DATATBLS_GetMonStatsTxtRecord(pUnit->nDataSet, nMonsterId);
    return pRecord ? pRecord->nBaseId : nMonsterId;
}
