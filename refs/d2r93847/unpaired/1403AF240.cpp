struct D2UnitStrc;

struct D2HirelingTxt
{
    unsigned char pad0000[0x0C];
    unsigned int dwAct;
};

const D2HirelingTxt* DATATBLS_GetHirelingTxtByClass(unsigned char nDataSet, int bExpansion, int nClassId); // 0x0000000140396730
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

// 0x00000001403AF240
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;

#line 778 "D2Common\\src\\Monsters\\Monsters.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const int bExpansion = UNITS_GetDataSet(pUnit) != 1;
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pRecord = DATATBLS_GetHirelingTxtByClass(nDataSet, bExpansion, nClassId);
    if (pRecord)
        return pRecord->dwAct;
    return 0;
}
