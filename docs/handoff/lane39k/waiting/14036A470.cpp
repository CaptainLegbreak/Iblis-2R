#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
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
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x28];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x68];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    void* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[7];
    struct D2UnitStrc* pUnit;               // 0x08
    char unk0x10[8];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* pNext;                       // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0xA8];
    int nOwnerType;                        // 0xE8
    int nOwnerId;                           // 0xEC
    char unk0xF0[0x10];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int nFlags;                   // 0x124
    unsigned int secondaryFlags;                 // 0x128
    int dwOwnerGUID;                            // 0x12C
    char unk0x130[0x18];
    struct UnitEvent* pEvents;              // 0x148
    char unk0x150[0x6D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x104];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x40];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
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
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
int D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
// iblis: differs its callers here use the result
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed;
    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}

__forceinline int AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    return D2GAME_ModeChange(pGame, &tModeChange, 1);
}
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->nFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 1:
    {
        int nMode = pUnit->mode;
        return nMode == 0 || nMode == 12;
    }
    case 0:
    {
        int nMode = pUnit->mode;
        return nMode == 0 || nMode == 17;
    }
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}

struct D2StatListStrc;
void sub_000000014034D920(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014034D920
int sub_0000000140334450(D2GameStrc* game, D2UnitStrc* unit, int nArg3, int nArg4, int nArg5);   // 0x0000000140334450
// iblis: differs the same object under the type this unit uses
void sub_0000000140334610(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int nArg5); // 0x0000000140334610
// iblis: differs the same object under the type this unit uses
struct D2SkillStrc;
void StartModeID(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nMode, int nTargetType, int nTargetId, int nArg7, int nArg8); // 0x00000001403398C0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode); // 0x0000000140238380
// iblis: differs the same object under the type this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char pad002[0x22];
    unsigned char nFlags;                  // 0x024
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x4C - 0x10];
    int nOwnerGUID;                         // 0x4C
};
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2SkillListStrc* pSkills = pUnit->pSkills;
    if (!pSkills)
        return nullptr;
    return (D2SkillStrc*)((void**)pSkills)[3];
}
__forceinline bool UNITS_IsAttacking(D2UnitStrc* pUnit)
{
    switch (pUnit->mode)
    {
    case 4:
    case 9:
    case 19:
        return true;
    case 13:
    {
        D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
        if (!pSkill)
            return false;
        D2SkillsTxt* pSkillsTxt = pSkill->pSkillsTxt;
        return pSkillsTxt && (pSkillsTxt->nFlags & 0x10);
    }
    }
    return false;
}
__forceinline void UNITS_StoreAttack(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (UNITS_IsAttacking(pUnit))
        STATLIST_SetUnitStat(pUnit, 0xB7, pGame->frame, 0);
}
__forceinline void UNITS_StoreLastAttackFrame(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0 && UNITS_IsAttacking(pUnit))
        STATLIST_SetUnitStat(pUnit, 0xB7, pGame->frame, 0);
}
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwner)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = (D2SkillStrc*)pUnit->pSkills->pFirstSkill;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwner)
            return pSkill;
        pSkill = pSkill->pNextSkill;
    }
    return nullptr;
}
inline D2SkillStrc* SKILLS_Get(D2UnitStrc* pUnit, int nSkillId, int nOwner)
{
    D2SkillListStrc* pInfo = pUnit->pSkills;
    if (!pInfo)
        return nullptr;
    D2SkillStrc* pSkill = (D2SkillStrc*)pInfo->pFirstSkill;
    if (!pSkill)
        return nullptr;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwner)
            return pSkill;
        pSkill = pSkill->pNextSkill;
    }
    return nullptr;
}
inline void UNITS_StopUsedSkill(D2UnitStrc* pUnit)
{
    if (pUnit->pSkills)
        ((void**)pUnit->pSkills)[3] = nullptr;
}

inline void StartModeAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2UnitStrc* pTarget)
{
    const int nTargetType = pTarget ? pTarget->dwUnitType : 6;
    const int nTargetId = pTarget ? pTarget->dwUnitId : -1;
    StartModeID(pGame, pUnit, pSkill, 7, nTargetType, nTargetId, 0, 0);
}

// Makes a unit attack another one: a player starts its plain attack anew, a monster goes into its attack mode.
// 0x000000014036A470
int sub_000000014036A470(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pTarget);
    D2_ASSERT(pGame);
    switch (pUnit->dwUnitType)
    {
    case 0:
        if (UNITS_IsDead(pUnit))
            break;
        if (!sub_0000000140334450(pGame, pUnit, 1, 0, 1))
        {
            UNITS_StoreAttack(pGame, pUnit);
            sub_0000000140334610(pGame, pUnit, 1, 0, 0);
        }
        StartModeAtUnit(pGame, pUnit, SKILLS_Get(pUnit, 0, -1), pTarget);
        break;
    case 1:
        sub_000000014034D920(pGame, pUnit);
        UNITS_StoreLastAttackFrame(pGame, pUnit);
        UNITS_ChangeAnimMode(pUnit, 1);
        UNITS_StopUsedSkill(pUnit);
        pUnit->dwOwnerGUID = -1;
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        break;
    }
    return 1;
}
