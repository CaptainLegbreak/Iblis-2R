// 0x000000014045A540  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo27_Tornado (1.14d 0x005AFA30). D2R hands both params to the pulse helper
// (0x140466EA0), which does the frame test, the damage and the collision.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int nSubMissileFrame[2];                         // +0x5C
};

struct D2SkillsTxt
{
    char _unk0x000[0x84];
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x088[0x19C - 0x88];
    int nNextHitDelayCalc;                           // +0x19C
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int sub_0000000140466EA0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nCount, int nPulses);   // 0x0000000140466EA0

// 0x000000014045A540
int sub_000000014045A540(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2602 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);

    int nParam0 = pMissilesTxtRecord->nSubMissileFrame[0];
    if (nParam0 <= 0)
    {
        nParam0 = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->nNextHitDelayCalc, nSkillId, nLevel);
        if (nParam0 < 1)
        {
            nParam0 = 1;
        }
    }

    int nParam1 = pMissilesTxtRecord->nSubMissileFrame[1];
    if (nParam1 <= 0)
    {
        nParam1 = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nLevel);
        if (nParam1 < 1)
        {
            nParam1 = 1;
        }
    }

    return sub_0000000140466EA0(pGame, pMissile, nParam0, nParam1);
}
