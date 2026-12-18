// 0x0000000140587E20  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt62_MinionSpawner (1.14d): the summon id, its position and spawn mode go into
// the used skill's parameters. In D2R param 1/2 hold the position, param 3 the summon id and param 4 the spawn mode.
struct D2GameStrc;
struct D2UnitStrc;

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800

// 0x0000000140587E20
int sub_0000000140587E20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    int nSpawnMode;
    int nX;
    int nY;
    const int nSummonId = D2GAME_GetSummonIdFromSkill(pUnit, 1, nSkillId, nSkillLevel, &nSpawnMode, &nX, &nY);
    pSkill->nParam1 = nX;
    pSkill->nParam2 = nY;
    pSkill->nParam3 = nSummonId;
    pSkill->nParam4 = nSpawnMode;
    return 1;
}
