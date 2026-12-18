// 0x0000000140445F10  Source/D2Game/Monster/MonsterMode.cpp
// Based on Iblis-Codex MONSTERMODE_StartAttackOrSkill (Source/D2Game/MONSTER/MonsterMode.cpp): starts an attack or skill
// mode: with the mode event enabled the path is recomputed (a pathless vulture, base 110, only takes the mode), then
// the combat mode is set and the used skill started. D2R reads the base id through 0x140105470 and fails a skill that
// does not start when the mode change asks so (+0x29).
struct D2UnitStrc;
struct D2DynamicPathStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2ModeChangeStrc
{
    int nMode;                                       // +0x00
    char _unk0x04[0x4];
    D2UnitStrc* pUnit;                               // +0x08
    char _unk0x10[0x19];
    unsigned char bFailIfSkillDoesNotStart;          // +0x29
};

int sub_0000000140448950(D2UnitStrc* pUnit, int nMode);   // 0x0000000140448950
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140341AC0(D2DynamicPathStrc* pPath);   // 0x0000000140341AC0
int sub_00000001401A2D90(D2UnitStrc* pUnit);   // 0x00000001401A2D90
short sub_0000000140105470(unsigned char nDataSet, int nMonsterId);   // 0x0000000140105470
void sub_0000000140340E70(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nParam1, int nParam2);   // 0x0000000140340E70
void sub_0000000140491130(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140491130
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_0000000140436480(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140436480

// 0x0000000140445F10
int MONSTERMODE_StartAttackOrSkill(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange)
{
    D2UnitStrc* pUnit = pModeChange->pUnit;
    if (sub_0000000140448950(pUnit, pModeChange->nMode))
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
        if (!sub_0000000140341AC0(pPath))
        {
            if (sub_0000000140105470(pGame->nDataSet, sub_00000001401A2D90(pUnit)) == 110)
            {
                sub_0000000140340E70(pPath, pUnit, 0, 1);
                sub_0000000140491130(pGame, pUnit, pModeChange->nMode);
                return 1;
            }

            return 0;
        }

        sub_0000000140340E70(pPath, pUnit, 0, 1);
    }

    sub_0000000140491130(pGame, pUnit, pModeChange->nMode);
    if (UNITS_GetUsedSkill(pUnit) && !sub_0000000140436480(pGame, pUnit) && pModeChange->bFailIfSkillDoesNotStart)
    {
        return 0;
    }

    return 1;
}
