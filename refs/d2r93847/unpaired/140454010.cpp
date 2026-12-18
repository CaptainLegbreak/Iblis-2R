// 0x0000000140454010  Source/D2Game/Missiles/MissMode.cpp
// D2R server missile damage function: the record's damage parameter (+0x9C), or when it is not positive the
// missile skill's second calc evaluated for the missile's owner, becomes the damage's calculated effect, with
// effect parameter 0x60.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x9C];
    int n9C;                                         // +0x9C
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[4];                          // +0x190
};

struct D2DamageStrc
{
    char _unk0x00[0x12C];
    int nCalculatedEffect;                           // +0x12C
    char _unk0x130[0x14];
    int nEffectParam;                                // +0x144
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160

// 0x0000000140454010
void sub_0000000140454010(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
#line 6231 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pMissile && UNITS_GetUnitType(pMissile) == 3);

#line 6232 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return;
    }

    int nValue = pMissilesTxtRecord->n9C;
    if (nValue <= 0)
    {
        const int nSkillId = sub_00000001403BC450(pMissile);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (pSkillsTxtRecord)
        {
            const int nSkillLevel = sub_00000001403BB470(pMissile);
            D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
            nValue = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        }
    }

    pDamage->nCalculatedEffect = nValue;
    pDamage->nEffectParam = 0x60;
}
