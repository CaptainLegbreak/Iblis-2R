// 0x0000000140586040  Source/D2Game/Skills/SkillAss.cpp
// Server skill do function 136 (Iblis-Codex SKILLS_SrvDo136_DeathMaul): creates the skill's first server missile
// and stretches its frame count by the distance to the target. Adapted from Iblis-Codex; D2R passes the cast id.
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
    char _unk0x6A[0x126];
    int dwCalc[4];                                   // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x1128];
    unsigned long long nMissileRecords;              // +0x1128
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_0000000140433700(D2GameStrc* pGame, D2UnitStrc* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissile, int nX, int nY);   // 0x0000000140433700
// iblis: differs it returns the missile it created (this caller tests rax and works on it)
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
void sub_000000014034DA60(D2UnitStrc* pUnit, int nSpeed);   // 0x000000014034DA60
int sub_00000001403BC3E0(D2UnitStrc* pMissile);   // 0x00000001403BC3E0
int sub_0000000140325370(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140325370
void sub_00000001403BDBC0(D2UnitStrc* pMissile, int nFrames);   // 0x00000001403BDBC0
void sub_00000001403BD450(D2UnitStrc* pMissile, int nFrame);   // 0x00000001403BD450

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x0000000140586040
int SKILLS_SrvDo136_DeathMaul(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nX;
    int nY;
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
    if (nMissileId <= 0 || nMissileId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMissileRecords))
    {
        return 0;
    }

    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    D2UnitStrc* pMissile = sub_0000000140433700(pGame, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), nMissileId, 0, 0);
    if (!pMissile)
    {
        return 0;
    }

    const int nSpeed = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nSpeed > 0)
    {
        sub_000000014034DA60(pMissile, nSpeed);
    }

    const int nTotalFrames = sub_00000001403BC3E0(pMissile);
    int nDistance = sub_0000000140325370(pUnit, nX, nY);
    if (nDistance < 1)
    {
        nDistance = 1;
    }

    int nFrame;
    if (static_cast<unsigned int>(nDistance) >= 10)
    {
        nFrame = nTotalFrames * nDistance / 12;
    }
    else
    {
        nFrame = nTotalFrames * nDistance / 24 + nTotalFrames / 2;
    }

    sub_00000001403BDBC0(pMissile, nFrame);
    sub_00000001403BD450(pMissile, nFrame);
    return 1;
}
