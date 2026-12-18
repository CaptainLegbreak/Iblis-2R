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
extern const unsigned int gLesserUndeadClassMask; // 0x0000000141D996DC
extern const unsigned int gGreaterUndeadClassMask; // 0x0000000141D996E0

// 0x00000001403AF2C0
int MONSTERS_IsUndead(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;

#line 309 "D2Common\\src\\Monsters\\Monsters.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId);
    if (!pRecord)
        return 0;
    const unsigned char nFlags = pRecord->nClassFlags;
    if ((nFlags & gLesserUndeadClassMask) != 0)
        return 1;
    if ((nFlags & gGreaterUndeadClassMask) != 0)
        return 1;
    return 0;
}
