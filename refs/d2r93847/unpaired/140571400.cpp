// 0x0000000140571400  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo043_ShockField (1.14d 0x005D5D70, SkillAss.cpp). D2R passes the game to the
// progressive calc (0x140571590) and the caster's cast id to the missiles-around-target helper (0x14056D4C0).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x84];
    int dwAuraRangeCalc;                             // +0x84
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_0000000140571590(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140571590
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_000000014056D4C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSubMissiles, int nAuraRange, int nSkillId, int nSkillLevel, int nCastId);   // 0x000000014056D4C0

// 0x0000000140571400
int sub_0000000140571400(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
    if (nMissileId < 0)
    {
        return 0;
    }

    const int nSubMissiles = sub_0000000140571590(pGame, pUnit, nSkillId, nSkillLevel);
    if (nSubMissiles <= 0)
    {
        return 0;
    }

    const int nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    return sub_000000014056D4C0(pGame, pUnit, pUnit, nMissileId, nSubMissiles, nAuraRange, nSkillId, nSkillLevel, GetUnitCastId(pUnit));
}
