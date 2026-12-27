#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
struct D2MonsterDataStrc
{
    char unk0x00[0x68];
    int nState;                             // 0x68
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
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short nAiParam1[3];                     // 0x90
    short nAiParam2[3];                     // 0x96
    short nAiParam3[3];                     // 0x9C
    short nAiParam4[3];                     // 0xA2
    short nAiParam5[3];                     // 0xA8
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
    unsigned char nDifficulty;              // 0x38
};
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8

inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014032EF00
// iblis: differs the caller tests eax after the call: it returns whether the unit moved

inline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// The turn of a monster that casts at a target once that has walked for some turns; it jumps to one far away, walks up to
// one less far, and else waits.
// 0x0000000140447500
void sub_0000000140447500(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* const pTarget = pAiTickParam->pTarget;
    const int nDistance = pAiTickParam->nTargetDistance;
    const D2MonStatsTxt* const pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (!pTarget)
    {
        sub_00000001403D47E0(pGame, pUnit, 25);
        return;
    }
    const int nMode = pTarget->mode;
    int bStanding = 0;
    switch (pTarget->dwUnitType)
    {
    case 0:
        bStanding = nMode == 1;
        break;
    case 1:
        bStanding = nMode == 1;
        break;
    }
    int bCast = 0;
    if (bStanding)
    {
        ++pAiTickParam->pAiControl->dwAiParam[0];
        bCast = pAiTickParam->pAiControl->dwAiParam[0] > pMonStatsTxt->nAiParam2[nDifficulty];
    }
    if (bCast || !bStanding)
        pAiTickParam->pAiControl->dwAiParam[0] = 0;
    if (bCast)
    {
        AITACTICS_UseSkill(pGame, pUnit, 4, 284, pTarget, 0, 0, 0);
        return;
    }
    if (nDistance > pMonStatsTxt->nAiParam3[nDifficulty])
    {
        const int nY = UNITS_GetYPosition(pTarget);
        const int nX = UNITS_GetXPosition(pTarget);
        D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pTarget);
        if (SUNIT_TeleportUnit(pGame, pUnit, pRoom, nX, nY, 0, 0))
        {
            sub_00000001403D47E0(pGame, pUnit, 25);
            return;
        }
    }
    if (nDistance > pMonStatsTxt->nAiParam1[nDifficulty])
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, 25);
}
