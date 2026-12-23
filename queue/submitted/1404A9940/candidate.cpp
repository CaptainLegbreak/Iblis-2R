#include <stdlib.h>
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
    char unk0x08[0x70 - 0x08];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    void* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x100 - 0x40];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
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
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
int sub_00000001404A9670(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404A9670
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    D2CoordStrc tCoord;                     // 0x10
};
inline D2CoordStrc UNITS_GetCoord(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2CoordStrc tCoord;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        tCoord = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;
        break;
    default:
        if (pUnit->pPath)
        {
            tCoord.nX = pUnit->pPath->nXPos;
            tCoord.nY = pUnit->pPath->nYPos;
        }
        else
        {
            tCoord.nX = 0;
            tCoord.nY = 0;
        }
        break;
    }
    return tCoord;
}

// (the pointer by reference: the original works the coordinates out again for each place that needs them)
inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* const& pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = ((D2StaticPathStrc*)pUnit->pPath)->tCoord;
        break;
    default:
        if (pUnit->pPath)
        {
            pCoord->nX = pUnit->pPath->nXPos;
            pCoord->nY = pUnit->pPath->nYPos;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

// The trap that shoots an arrow at a target that stands in its row (the row twin of 0x1404A9750).
// 0x00000001404A9940
void sub_00000001404A9940(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (nDistance < pMonStatsTxt->wAiParam[0][nDifficulty] || nDistance > pMonStatsTxt->wAiParam[1][nDifficulty])
    {
        sub_000000014042C5B0(pGame, pUnit, 40);
        return;
    }
    D2CoordStrc tUnitCoord = UNITS_GetCoord(pUnit);
    D2CoordStrc tTargetCoord;
    UNITS_GetCoords(pTarget, &tTargetCoord);
    if (abs(tUnitCoord.nY - tTargetCoord.nY) <= 2 && pGame->frame > pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = pMonStatsTxt->wAiParam[2][nDifficulty] + pGame->frame;
        if (sub_00000001404A9670(pGame, pUnit) != 1)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (pMonStatsTxt->nSkill[0] >= 0)
        {
            pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[3][nDifficulty] + pGame->frame;
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
    }
    sub_000000014042C5B0(pGame, pUnit, 30);
}
