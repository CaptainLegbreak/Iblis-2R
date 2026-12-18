// 0x00000001405714E0  D2Game\src\Skills\SkillAss.cpp  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo045_Sentry (1.14d): mark the caster (unit flag 0x40), then summon the trap
// at the target position; D2R passes the caster's cast id to the summon.
struct D2UnitStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_000000014056E6A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, int nCastId);   // 0x000000014056E6A0

// 0x00000001405714E0
int sub_00000001405714E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    if (!sub_000000014056E6A0(pGame, pUnit, nX, nY, pSkillsTxtRecord, nSkillId, nSkillLevel, GetUnitCastId(pUnit)))
    {
        return 0;
    }

    return 1;
}
