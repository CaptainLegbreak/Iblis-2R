// Adapted from Iblis-Codex SKILLS_StartBasicAttack (1.14d, Source/D2Game/Skills/Skills.cpp) and D2MOO (MIT). D2R
// sets a player's walk mode first and leaves dead players alone; the combat mode and the used skill are reset for
// monsters only.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2SkillStrc;

struct D2MonsterModeEvent
{
    void* _unk0x00[2];
    D2UnitStrc* pOwner;                              // +0x10
    void* _unk0x18[3];
};

D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs an unsigned GUID keeps the caller's mov r8d, -1 (as 0x14033E1E0's callers)
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned int nOwnerGUID);   // 0x000000014034F430
// iblis: differs an unsigned owner GUID keeps the caller's mov r8d, -1
void StartModeID(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2SkillStrc* pSkill, int nMode, int nUnitType, int nTargetGUID, int bAllowReEnter, int nUnk);   // 0x000000014042D020
void sub_000000014042D2C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nMode, int nArg5, int nArg6, int nArg7, int nArg8);   // 0x000000014042D2C0
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
void sub_0000000140491130(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140491130

// 0x0000000140438CB0
int SKILLS_StartBasicAttack(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* hTarget)
{
#line 5200 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pUnit);
#line 5201 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(hTarget);
#line 5202 "D2Game\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pGame);

    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        if (!sub_000000014034C2C0(pUnit))
        {
            sub_000000014042D2C0(pGame, pUnit, nullptr, 1, 0, 0, 1, 0);
            D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, 0, -1);
            StartModeID(pGame, pUnit, pSkill, 7, UNITS_GetUnitType(hTarget), UNITS_GetUnitId(hTarget, "D2Game\\src\\Skills\\Skills.cpp", 5216), 0, 0);
        }
        break;

    case 1:
    {
        sub_0000000140491130(pGame, pUnit, 1);
        sub_000000014034F430(pUnit, nullptr, -1);
        D2MonsterModeEvent tModeChange;
        sub_00000001404471E0_InitModeEvent(pUnit, 4, &tModeChange);
        tModeChange.pOwner = hTarget;
        sub_00000001404475C0_SetMode(pGame, &tModeChange, 1);
        break;
    }
    }

    return 1;
}
