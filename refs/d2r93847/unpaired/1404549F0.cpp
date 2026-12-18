// 0x00000001404549F0  Source/D2Game/Missiles/MissMode.cpp
// D2R-only server missile damage function 17 (missiles.txt pSrvDmgFunc), used by ringoffire: the record's
// +0xB4 missile formula (not below 0), as a percentage, goes to the damage through 0x140449E50.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DamageStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0xB4];
    int nB4;                                         // +0xB4
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
D2UnitStrc* sub_0000000140490300_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nCalc, int nMissileId, int nSkillLevel);   // 0x00000001403B4A90
void sub_0000000140449E50(D2DamageStrc* pDamage, float fValue);   // 0x0000000140449E50

// 0x00000001404549F0
void sub_00000001404549F0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage)
{
#line 6473 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
#line 6474 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pMissilesTxtRecord);
    if (!pMissilesTxtRecord || pMissilesTxtRecord->nB4 == -1)
    {
        return;
    }

    const int nSkillLevel = sub_00000001403BB470(pMissile);
#line 6479 "D2Game\\src\\Missiles\\MissMode.cpp"
    const int nMissileId = UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__);
    const int nCalc = pMissilesTxtRecord->nB4;
    D2UnitStrc* pOwner = sub_0000000140490300_GetOwner(pGame, pMissile);
    int nValue = MISSILE_EvaluateMissileFormula(pGame->nDataSet, pMissile, pOwner, nCalc, nMissileId, nSkillLevel);
    if (nValue < 0)
    {
        nValue = 0;
    }

    sub_0000000140449E50(pDamage, (float)(nValue / 100.0));
}
