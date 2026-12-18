// 0x000000014057D400  Source/D2Game/Skills/SkillMonst.cpp
// iblis: std:c++17
// Server skill do function 85 (Iblis-Codex SKILLS_SrvDo085_UnholyBolt_ShamanFire): fires the skill's first server
// missile, moved by the monster's chain offset. Adapted from Iblis-Codex; D2R asserts both range checks, passes the
// cast id and marks every missile but 81.
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x00[0x1B4];
    unsigned char bUnk0x1B4;                           // +0x1B4
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;              // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
int DATATBLS_GetMonsterChainInfo(unsigned int nDataSet, int nId, int* pMaxChainId, int* pChainId);   // 0x0000000140396C30
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nArg7, int nArg8, int nArg9, int nArg10, int nArg11);   // 0x00000001404333F0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014057D400
int SKILLS_SrvDo085_UnholyBolt_ShamanFire(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nBaseMissileId = pSkillsTxtRecord->wSrvMissileA;
#line 178 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nBaseMissileId >= 0 && nBaseMissileId < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords));
    if (nBaseMissileId < 0 || nBaseMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    int nMissileOffset;
#line 187 "D2Game\\src\\Skills\\SkillMonst.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    DATATBLS_GetMonsterChainInfo(pGame->nDataSet, nClassId, nullptr, &nMissileOffset);
    const int nMissileId = nBaseMissileId + nMissileOffset;
#line 190 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(nMissileId >= 0 && nMissileId < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet));
    if (nMissileId < 0 || nMissileId >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    D2UnitStrc* pMissile = sub_00000001404333F0(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 0);
    if (pMissile && nMissileId != 81)
    {
        pMissile->bUnk0x1B4 = 1;
    }

    return 1;
}
