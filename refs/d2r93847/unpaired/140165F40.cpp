// UnitInspector.cpp: evaluates a missile calc for the inspected missile (+8): MISSILE_EvaluateMissileFormula with
// the missile's data set, its owner, the calc and level read from the arguments, and its class id.

struct D2UnitStrc;

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2UnitStrc* CUNIT_GetOwnerUnit(D2UnitStrc* pUnit);   // 0x000000014009A7B0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x00000001403B4A90

struct sub_0000000140165F40_Inspector
{
    void* pUnk00;
    D2UnitStrc* pUnit;                                 // +0x08
};

// 0x0000000140165F40
int sub_0000000140165F40(sub_0000000140165F40_Inspector* pInspector, const unsigned int* pCalc, const int* pLevel)
{
    const int nLevel = *pLevel;
    const unsigned int nCalc = *pCalc;
#line 401 "D2Client\\src\\Debug\\UnitInspector.cpp"
    const int nMissileId = UNITS_GetUnitClassId(pInspector->pUnit, __FILE__, __LINE__);
    D2UnitStrc* pOwner = CUNIT_GetOwnerUnit(pInspector->pUnit);
    D2UnitStrc* pMissile = pInspector->pUnit;
    const unsigned char nDataSet = UNITS_GetDataSet(pMissile);
    return MISSILE_EvaluateMissileFormula(nDataSet, pMissile, pOwner, nCalc, nMissileId, nLevel);
}
