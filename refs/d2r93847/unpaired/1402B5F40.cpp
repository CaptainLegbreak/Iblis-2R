// 0x00000001402B5F40  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock). Client side of a skill that fires missiles: the count is the skill's calc (+0x1A0); the
// missile is the skill's own (+0x140) when valid, else the one 0x14033B290 picks for the unit. Hands both to
// 0x1402B6060. Skill field names after D2MOO's D2SkillsTxt (MIT); offsets are x64.

struct D2UnitStrc;

struct D2SkillsTxt
{
    unsigned char pad0000[0x24];
    unsigned char nFlags24;                            // +0x24
    unsigned char pad0025[0x140 - 0x25];
    short wSrvMissile;                                 // +0x140
    unsigned char pad0142[0x1A0 - 0x142];
    int dwCalc1A0;                                     // +0x1A0
};

extern const unsigned char g_0000000141D996D4;   // 0x0000000141D996D4

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
void sub_000000014034E790_SetUnitFlag40(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int sub_00000001403B7490(D2UnitStrc* pUnit);   // 0x00000001403B7490
int sub_000000014033B290(D2UnitStrc* pUnit, int* pSkillLevel);   // 0x000000014033B290
bool sub_00000001402B6060(D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel, int nCount, int nMissile, bool bFlag, bool bClient);   // 0x00000001402B6060

// 0x00000001402B5F40
int sub_00000001402B5F40_FireMissiles(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxt)
    {
        return 0;
    }

    sub_000000014034E790_SetUnitFlag40(pUnit, 1);
    const int nCount = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxt->dwCalc1A0, nSkillId, nSkillLevel);
    if (nCount <= 0)
    {
        return 0;
    }

    if (pSkillsTxt->wSrvMissile > -1 && pSkillsTxt->wSrvMissile < sub_00000001401B89A0_GetMissilesTxtCount(nDataSet))
    {
        const int nMissile = pSkillsTxt->wSrvMissile;
        return sub_00000001402B6060(pUnit, pSkillsTxt, nSkillId, nSkillLevel, nCount, nMissile, (pSkillsTxt->nFlags24 & g_0000000141D996D4) != 0, true);
    }

    if (sub_00000001403B7490(pUnit))
    {
        const int nMissile = sub_000000014033B290(pUnit, &nSkillLevel);
        return sub_00000001402B6060(pUnit, pSkillsTxt, nSkillId, nSkillLevel, nCount, nMissile, false, true);
    }

    return 1;
}
