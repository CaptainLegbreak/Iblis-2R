struct D2UnitStrc;
struct D2MonStats2Txt
{
    unsigned char pad0000[0x104];
    unsigned char nModeEnabledWhenMovingFlags[4];
};
struct D2MonsterModeQuery
{
    int nMode;
    int bMoving;
};
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400975B0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
extern const unsigned int gdwBitMasks[8]; // 0x0000000141D996D0

// 0x00000001403B05F0
int MONSTERS_GetModeEnabledWhenMoving(D2UnitStrc* pUnit, const D2MonsterModeQuery* pQuery)
{
    if (!pUnit || !pQuery || !pQuery->bMoving || pQuery->nMode >= 16)
        return 0;
#line 1032 "D2Common\\src\\Monsters\\Monsters.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pRecord = DATATBLS_GetMonStats2TxtRecord(nDataSet, nClassId);
    if (!pRecord)
        return 0;
    const long long nMode = pQuery->nMode;
    return pRecord->nModeEnabledWhenMovingFlags[nMode >> 3] & gdwBitMasks[nMode & 7];
}
