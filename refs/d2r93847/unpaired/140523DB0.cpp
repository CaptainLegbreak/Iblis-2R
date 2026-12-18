#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char aUnknown[0x106];
    unsigned char nDataFlag;
};

struct D2SkillsTxt
{
    char aUnknown[0x194];
    int nRingParamCalc;
    int nMissileCountCalc;
};

struct D2DataTables
{
    char aUnknown[0x1128];
    unsigned __int64 nMissileRecords;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataFlag, int nSkillId); // 0x0000000140097790
const D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag); // 0x0000000140300A90
int GetUnitCastId(D2UnitStrc* pUnit); // 0x000000014034B6C0
void sub_000000014034E790(D2UnitStrc* pUnit, int bEnabled); // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataFlag, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
int sub_00000001403C4860(unsigned char nDataFlag, int nMissileId, int nSkillLevel); // 0x00000001403C4860
void sub_0000000140435AE0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pCenter, int nRingParam, int nMissileId, int nSkillId, int nSkillLevel, int nUnitParam, int nMissileCount); // 0x0000000140435AE0
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId); // 0x0000000140571700

template <class T, class U>
static __forceinline T NarrowMissileCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x0000000140523DB0
int sub_0000000140523DB0_CreateMissileRing(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    sub_000000014034E790(pUnit, 1);
    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataFlag, nSkillId);
    if (!pSkill)
        return 0;

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
#line 197 "D2Game\\src\\Skills\\SkillWar.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < NarrowMissileCount<int>(DATATBLS_GetDataTables(pGame->nDataFlag)->nMissileRecords));
    if (nMissileId < 0 || nMissileId >= NarrowMissileCount<int>(DATATBLS_GetDataTables(pGame->nDataFlag)->nMissileRecords))
        return 0;

    int nMissileCount = sub_00000001403C4860(pGame->nDataFlag, nMissileId, nSkillLevel);
    nMissileCount += sub_00000001403B5160(pGame->nDataFlag, pUnit, pSkill->nMissileCountCalc, nSkillId, nSkillLevel);
    const int nRingParam = sub_00000001403B5160(pGame->nDataFlag, pUnit, pSkill->nRingParamCalc, nSkillId, nSkillLevel);
    const int nUnitParam = GetUnitCastId(pUnit);
    sub_0000000140435AE0(pGame, pUnit, pUnit, nRingParam, nMissileId, nSkillId, nSkillLevel, nUnitParam, nMissileCount);
    return 1;
}
