// 0x0000000140567A20  Source/D2Game/Skills/SkillBar.cpp
// Server skill do function 74 (Iblis-Codex SKILLS_SrvDo074_DoubleThrow): throws the weapon's missile and gives it
// the skill's damage percentage and to-hit bonus. Adapted from Iblis-Codex; D2R passes the cast id.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc[4];                                   // +0x190
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* sub_00000001404242B0(D2UnitStrc* pUnit);   // 0x00000001404242B0
int ITEMS_GetMissileType(D2UnitStrc* pItem);   // 0x0000000140371B60
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_0000000140432F90(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nArg7, int nArg8, int nArg9, int nArg10, int nArg11);   // 0x0000000140432F90
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nArg7, int nArg8, int nArg9, int nArg10, int nArg11);   // 0x00000001404333F0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_000000014033DEB0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg3, int nArg4, void* pArg5);   // 0x000000014033DEB0
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0

// 0x0000000140567A20
int SKILLS_SrvDo074_DoubleThrow(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pItem = sub_00000001404242B0(pUnit);
    if (!pItem)
    {
        return 0;
    }

    const int nMissileId = ITEMS_GetMissileType(pItem);
    if (nMissileId <= 0 || nMissileId >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    D2UnitStrc* pMissile;
    if (ITEMS_CheckItemTypeId(pItem, 38))
    {
        pMissile = sub_0000000140432F90(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 1);
    }
    else
    {
        pMissile = sub_00000001404333F0(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 1);
    }

    if (pMissile)
    {
        const int nDamagePercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        const int nToHit = sub_000000014033DEB0(pUnit, pItem, 0, 0, nullptr);
        sub_00000001402F34F0(pMissile, 25, nDamagePercent, 0);
        sub_00000001402F34F0(pMissile, 19, nToHit, 0);
    }

    return 1;
}
