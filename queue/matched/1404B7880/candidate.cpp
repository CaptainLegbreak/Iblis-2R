#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x70 - 0x48];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x10 - 0x08];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x70 - 0x14];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.target = pTargetUnit;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
struct D2LevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x0000000140336780
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x38 - 0x01];
    UnitEvent* pNext;                       // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}
inline void EVENT_FreeThinkEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == 2)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
// Thinks again after so many frames.
inline void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    EVENT_FreeThinkEvents(pGame, pUnit);
    EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}
inline void AITACTICS_IdleInNeutralMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    if (!pUnit || pUnit->mode != 1)
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 1, pUnit);
    AITACTICS_Idle(pGame, pUnit, nFrames);
}
D2UnitStrc* sub_0000000140414D20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x0000000140414D20

// A town fighter: outside town attacks or walks to a target it finds, by its third AI parameters; otherwise strolls near where it stands.
// 0x00000001404B7880
void sub_00000001404B7880(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (!pUnit || pUnit->mode != 1)
    {
        AITACTICS_IdleInNeutralMode(pGame, pUnit, 5);
        return;
    }
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (!DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        int nDistance;
        int bInMeleeRange;
        D2UnitStrc* pTarget = sub_0000000140414D20(pGame, pUnit, pAiTickParam->pAiControl, &nDistance, &bInMeleeRange, nDifficulty);
        if (pTarget)
        {
            if (bInMeleeRange)
            {
                if ((int)(SEED_Roll(pSeed) % 100) < 80)
                {
                    if (pUnit->dwFlags & 0x200)
                    {
                        const short nMode = pAiTickParam->pMonstatsTxt->wAiParam[2][nDifficulty];
                        const short nSkill = pAiTickParam->pMonstatsTxt->wAiParam[1][nDifficulty];
                        if (nSkill > 0)
                            AITACTICS_UseSkill(pGame, pUnit, pAiTickParam->pMonstatsTxt->nSkillMode[nSkill - 1], pAiTickParam->pMonstatsTxt->nSkill[nSkill - 1], pTarget, 0, 0);
                        else
                            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);
                    }
                    else
                    {
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    }
                    return;
                }
                goto idle;
            }
            if ((int)(SEED_Roll(pSeed) % 100) < 30)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
            goto idle;
        }
    }
    if ((int)(SEED_Roll(pSeed) % 100) < 20)
    {
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
        return;
    }
idle:
    sub_000000014042C5B0(pGame, pUnit, 10);

}
