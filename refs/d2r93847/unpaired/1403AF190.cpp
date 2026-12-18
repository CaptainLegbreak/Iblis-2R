struct D2UnitStrc;

struct D2MonStatsTxt
{
    unsigned char pad0000[0x3D];
    unsigned char nClassFlags;
};

const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
extern const unsigned char gDemonClassMask; // 0x0000000141D996E4

// 0x00000001403AF190
int MONSTERS_IsDemon(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;

#line 286 "D2Common\\src\\Monsters\\Monsters.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId);
    return pRecord && (pRecord->nClassFlags & gDemonClassMask) != 0;
}
