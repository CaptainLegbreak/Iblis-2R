// Leap Attack's server-side do function. Shape from Iblis-Codex's SKILLS_SrvDo078_LeapAttack (SkillBar.cpp);
// D2R adds a player-only missile on landing (missile id from sub_0000000140571700) and keeps the callees' D2R order.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nUnused);   // 0x000000014033DD40
int SKILLS_GetFlags(D2SkillStrc* pSkill);   // 0x000000014033CC00
int SKILLS_Leap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014056B5E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_0000000140435980(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSkillId, int nSkillLevel, int nCastId, int nUnused);   // 0x0000000140435980
D2UnitStrc* SKILLS_FindLeapAttackTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014056AD90
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkill);   // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void D2GAME_SKILLS_RewindSkillEx(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFlags);   // 0x00000001404914E0
int SKILLS_SetVelocityForLeap(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014056BB10
int SKILLS_ApplyLeapAttackDamage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014056B170
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20

// 0x0000000140568920
int SKILLS_SrvDo078_LeapAttack(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
#line 2528 "D2Game\\src\\Skills\\SkillBar.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
    {
        return 0;
    }

    const int nSkillFlags = SKILLS_GetFlags(pSkill);
    if (nSkillFlags & 0x100)
    {
        if (SKILLS_Leap(pGame, pUnit, pSkill))
        {
            if (UNITS_GetUnitType(pUnit) == 0)
            {
                const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
                if (nMissileId >= 0 && nMissileId < sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
                {
                    sub_0000000140435980(pGame, pUnit, pUnit, nMissileId, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0);
                }
            }

            if (!SKILLS_FindLeapAttackTarget(pGame, pUnit, pSkill))
            {
                EVENT_DeleteEvent(pGame, pUnit, 1, 0);
                EVENT_SetEvent(pGame, pUnit, 1, pGame->dwGameFrame + 4, 0, 0, 0);
                return 0;
            }

            D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, 16);
        }

        return 1;
    }

    if (nSkillFlags & 0x80)
    {
        return SKILLS_SetVelocityForLeap(pGame, pUnit, pSkill);
    }

    if (SKILLS_GetFlags(pSkill) & 0x200)
    {
        return SKILLS_ApplyLeapAttackDamage(pGame, pUnit, nSkillId, nSkillLevel);
    }

    SKILLS_SetFlags(pSkill, 0x1000);
    return 1;
}
