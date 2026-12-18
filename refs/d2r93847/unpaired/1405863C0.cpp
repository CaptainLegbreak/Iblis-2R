// 0x00000001405863C0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo132_ImpFireMissile (1.14d 0x005D2090). D2R narrows the missiles record count
// (Fog NarrowCast.h) in an inlined count getter (as 0x1401B89A0 does) and passes the cast id to the missile.
#include "D2Assert.h"

struct D2UnitStrc;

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
    char _unk0x000[0x1128];
    unsigned __int64 nMissileRecords;                // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int DATATBLS_GetMonsterChainInfo(unsigned int nDataSet, int nId, int* pMaxChainId, int* pChainId);   // 0x0000000140396C30
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nOffsetX, int nOffsetY, int a11);   // 0x00000001404333F0

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

static __forceinline int GetMissilesTxtCount(unsigned char nDataSet)
{
    return NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nMissileRecords);
}

// 0x00000001405863C0
int sub_00000001405863C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
    if (nMissileId <= 0 || nMissileId >= GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    int nMissileOffset;
#line 744 "D2Game\\src\\Skills\\SkillEMonst.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    DATATBLS_GetMonsterChainInfo(pGame->nDataSet, nClassId, nullptr, &nMissileOffset);
    sub_00000001404333F0(pGame, nMissileOffset + nMissileId, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 0);
    return 1;
}
