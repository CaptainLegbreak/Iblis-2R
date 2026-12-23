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
    char unk0x00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char unk0x1C[0x38 - 0x1C];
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
    int mode;                                 // 0x0C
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
    char unk0x00[0x8A];
    unsigned char nAIdel[3];                // 0x8A
    char unk0x8D[0x90 - 0x8D];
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
    char unk0x58[0x60 - 0x58];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonStats2Txt
{
    char unk0x00[0x0E];
    unsigned char nMeleeRng;                // 0x0E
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
    D2MonStats2Txt* pMonstats2Txt;          // 0x30
    char unk0x38[0x3C - 0x38];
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
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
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
__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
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
__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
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
int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x000000014042D620
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollUnitSeed(pUnit) % 100;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
struct Record_1401B7560
{
    char unk0x00[0xA0];
    short nState;                       // 0xA0
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
int sub_0000000140282EB0(Unit* pUnit, Unit* pTarget, int nMask);   // 0x0000000140282EB0

// AITHINK: keeps its aura up, casts at its feet when the way to the target is blocked, and otherwise throws its first skill, strikes or closes in.
// 0x00000001404A4C40
void sub_00000001404A4C40(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int bCombat = pAiTickParam->bCombat;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned int nDifficulty = (unsigned int)(unsigned long long)pAiTickParam->nDifficulty;
    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    if (pMonStatsTxt->nSkill[1] >= 0)
    {
        Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, pMonStatsTxt->nSkill[1]);
        if (pRecord && pRecord->nState >= 0 && !sub_000000014029D380(pUnit, pRecord->nState))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], nullptr, 0, 0);
            return;
        }
    }
    if (sub_0000000140282EB0((Unit*)pUnit, (Unit*)pTarget, 6))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], nullptr, nX, nY);
        return;
    }
    if (pAiControl->dwAiParam[1])
    {
        sub_000000014042C5B0(pGame, pUnit, pAiControl->dwAiParam[1]);
        pAiControl->dwAiParam[1] = 0;
        return;
    }
    if (!bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < 10 && pAiControl->dwAiParam[2] <= 0 && (int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[2][nDifficulty])
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
            pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[4][nDifficulty];
            pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[5][nDifficulty];
            return;
        }
        if (pAiControl->dwAiParam[2] > 0 || (int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty])
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            return;
        }
        if (nDistance > 10)
        {
            sub_000000014042D620(pGame, pUnit, pTarget, 2, 6, 9);
            return;
        }
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAIdel[nDifficulty]);
        return;
    }
    if (pAiControl->dwAiParam[2] > 0 || (int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        if (pAiControl->dwAiParam[2] > 0)
            --pAiControl->dwAiParam[2];
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    pAiControl->dwAiParam[2] = 0;
    if (pMonStatsTxt->nSkill[0] >= 0 && (int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[3][nDifficulty])
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
        pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[4][nDifficulty];
        pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[5][nDifficulty];
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAIdel[nDifficulty]);
}
