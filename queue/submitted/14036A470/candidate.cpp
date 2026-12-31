#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char pad02[0x22];
    unsigned char nFlags;                   // 0x24
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                       // 0x00
    D2SkillStrc* next;                      // 0x08
    char pad10[0x4C - 0x10];
    int nOwnerGUID;                              // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char pad08[0x10];
    D2SkillStrc* pUsedSkill;             // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char pad010[0x100 - 0x10];
    D2SkillListStrc* skills;                // 0x100
    char pad108[0x124 - 0x108];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
};
struct D2GameStrc
{
    char pad000[0x170];
    int dwGameFrame;                        // 0x170
};
struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_000000014034D920(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014034D920
void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void UNITS_ChangeAnimMode(D2UnitStrc*, int);   // 0x0000000140238380
// iblis: differs its result isn't used here
int sub_0000000140334450(D2GameStrc* game, D2UnitStrc* unit, int nArg3, int nArg4, int nArg5);   // 0x0000000140334450
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140334610(D2GameStrc* game, D2UnitStrc* unit, int mode, int nArg4, int nArg5);   // 0x0000000140334610
// iblis: differs this caller passes two more arguments (r9 and the first stack slot), which the call keeps
void StartModeID(D2GameStrc*, D2UnitStrc*, D2SkillStrc*, int, int, int, int, int);   // 0x00000001403398C0
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x000000014038C4A0

__forceinline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwner)
{
    if (!pUnit->skills)
        return nullptr;
    D2SkillStrc* p = pUnit->skills->pFirstSkill;
    if (!p)
        return nullptr;
    while (p)
    {
        if (p->pSkillsTxt->nSkillId == nSkillId && p->nOwnerGUID == nOwner)
            return p;
        p = p->next;
    }
    return nullptr;
}
// Marks the frame in which a player leaves a mode that needs it.
__forceinline void MarkFrame(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    switch (pUnit->mode)
    {
    case 13:
        if (!pUnit->skills || !pUnit->skills->pUsedSkill || !pUnit->skills->pUsedSkill->pSkillsTxt || !(pUnit->skills->pUsedSkill->pSkillsTxt->nFlags & 0x10))
            break;
    case 4:
    case 9:
    case 19:
        STATLIST_SetUnitStat(pUnit, 0xB7, pGame->dwGameFrame, 0);
        break;
    }
}
__forceinline void SetAnimMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode)
{
    sub_000000014034D920(pGame, pUnit);
    if (pUnit->dwUnitType == 0)
        MarkFrame(pGame, pUnit);
    UNITS_ChangeAnimMode(pUnit, nMode);
}
__forceinline void ClearCurrentSkill(D2UnitStrc* pUnit)
{
    if (pUnit->skills)
        pUnit->skills->pUsedSkill = nullptr;
    pUnit->dwOwnerGUID = -1;
}
__forceinline bool PLAYER_IsDead(D2UnitStrc* pUnit)
{
    return (pUnit->dwFlagEx & 0x10000) || pUnit->mode == 0 || pUnit->mode == 0x11;
}

struct Target { int nType; int nId; };
__forceinline void StartTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nMode, const Target& t) { StartModeID(pGame, pUnit, pSkill, nMode, t.nType, t.nId, 0, 0); }

// Has a unit hit a target at once: a player with its plain attack, a monster by going into its attack mode.
// 0x000000014036A470
int sub_000000014036A470(D2GameStrc* ptGame, D2UnitStrc* hUnit, D2UnitStrc* hTarget)
{
    D2_ASSERT(hUnit);
    D2_ASSERT(hTarget);
    D2_ASSERT(ptGame);
    switch (hUnit->dwUnitType)
    {
    case 0:
    {
        if (PLAYER_IsDead(hUnit))
            break;
        if (!sub_0000000140334450(ptGame, hUnit, 1, 0, 1))
        {
            MarkFrame(ptGame, hUnit);
            sub_0000000140334610(ptGame, hUnit, 1, 0, 0);
        }
        D2SkillStrc* pSkill = SKILLS_GetSkillById(hUnit, 0, -1);
        Target tTarget = { hTarget->dwUnitType, hTarget->dwUnitId };
        StartModeID(ptGame, hUnit, pSkill, 7, tTarget.nType, tTarget.nId, 0, 0);
        break;
    }
    case 1:
    {
        SetAnimMode(ptGame, hUnit, 1);
        ClearCurrentSkill(hUnit);
        ModeChange tModeChange;
        sub_000000014038CB80(hUnit, 4, &tModeChange);
        tModeChange.target = hTarget;
        D2GAME_ModeChange(ptGame, &tModeChange, 1);
        break;
    }
    }
    return 1;
}
