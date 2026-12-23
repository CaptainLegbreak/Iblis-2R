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
    char unk0x150[0x178 - 0x150];
    int cachedType;                         // 0x178
    int cachedKind;                         // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
    char unk0x188[0x1BD - 0x188];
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
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs the third argument is the unit to walk to, passed whole in r8
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct Game;
struct Unit;
void sub_000000014042C680(Game* game, Unit* unit, int delay);   // 0x000000014042C680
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
void sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x0000000140336780
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x04 - 0x01];
    int nFrame;                             // 0x04
    char unk0x08[0x38 - 0x08];
    UnitEvent* pNext;                       // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x000000014042D620
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* const& pMonsterData = pUnit->pMonsterData;
    if (pMonsterData)
        return pMonsterData->pPathInfo;
    return nullptr;
}
// How the monster moves next: its path type, speed and distance; 0 leaves one as it is.
inline void MONSTERMODE_SetVelocityParams(D2PathInfoStrc* pPathInfo, int nPathType, int nVelocity, unsigned char nMaxDistance)
{
    if (nPathType)
        pPathInfo->nField20 = nPathType;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nMaxDistance)
    {
        if (nMaxDistance >= 78)
            nMaxDistance = 77;
        pPathInfo->nMaxDistance = nMaxDistance;
    }
}
inline void AITACTICS_SetAiParam(D2UnitStrc* pUnit, int nParam, int nValue, unsigned char nArg)
{
    MONSTERMODE_SetVelocityParams(MONSTERS_GetPathInfo(pUnit), nParam, nValue, nArg);
}
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}
// Walks to the target along one of two kinds of path.
__forceinline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x30 - 0x24];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
    char unk0x3C[0x68 - 0x3C];
};
#define AI_MAX(a, b) ((a) > (b) ? (a) : (b))
inline int AI_Max(int a, int b)
{
    return a > b ? a : b;
}
inline const int& AI_MaxRef(const int& a, const int& b)
{
    return a < b ? b : a;
}
#define AI_MIN(a, b) ((a) < (b) ? (a) : (b))
inline int AI_Min(int a, int b)
{
    return a < b ? a : b;
}
inline const int& AI_MinRef(const int& a, const int& b)
{
    return b < a ? b : a;
}
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
int sub_000000014049AA80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x000000014049AA80
void sub_000000014049A5E0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A5E0
int AITHINK_TryRestoreGroundCollision(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A820
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
void sub_000000014042D4A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014042D4A0
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pSource, int nSize, unsigned int nMask, unsigned int nOtherMask, int nStep, int nMaxDistance, int bAdjacent);   // 0x00000001402ACDB0
// iblis: differs the room and the point under the type names this unit uses
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
__forceinline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
    return pUnit->width;
}
__forceinline int COLLISION_GetFreeCoordinates(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, unsigned int nMask, int bAdjacent)
{
    return FreeCoordinatesImpl(pRoom, pCoord, nullptr, nSize, nMask, nMask, 1, 50, bAdjacent) != nullptr;
}
__forceinline int SEED_RollMasked(D2SeedStrc* pSeed, unsigned int nMax)
{
    return AI_RollSeed(pSeed) & (nMax - 1);
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
__forceinline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
__forceinline void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}

// AITHINK_Fn023_Vulture: flies off when nothing is near, circles above, comes down to a corpse or a target close by, and strikes.
// 0x000000014049ABC0
void sub_000000014049ABC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    int nState = pAiControl->dwAiParam[0];
    if (!pTarget)
    {
        if (nState >= 1)
        {
            if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
            {
                sub_000000014042D620(pGame, pUnit, pUnit, 9, 2, 3);
                AITACTICS_Idle(pGame, pUnit, 12);
                pAiControl->dwAiParam[0] = -1;
                return;
            }
        }
        else
        {
            AITACTICS_Idle(pGame, pUnit, 12);
            return;
        }
    }
    const int bFar = sub_0000000140413030(pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)) > 144;
    if (pTarget)
    {
        if (UNITS_GetRoom(pTarget) != UNITS_GetRoom(pUnit) && bFar)
        {
            if (nState >= 1)
            {
                if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
                {
                    sub_000000014042D620(pGame, pUnit, pUnit, 9, 2, 3);
                    AITACTICS_Idle(pGame, pUnit, 12);
                    pAiControl->dwAiParam[0] = -1;
                    return;
                }
            }
            else
            {
                sub_000000014042D620(pGame, pUnit, pTarget, 2, 9, 0);
                return;
            }
        }
    }
    if (!nState && !AIGENERAL_GetMinionOwner(pUnit) && pTarget && bFar && AI_RollPercentage(pUnit) < 60)
    {
        sub_000000014049A5E0(pGame, pUnit);
        pAiControl->dwAiParam[0] = SEED_RollMasked(&pUnit->pSeed, 8) + 24;
        sub_000000014042D620(pGame, pUnit, pTarget, 8, 8, 8);
        AITACTICS_Idle(pGame, pUnit, 12);
        return;
    }
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.nDistance = 121;
    tArgs.nLifePercent = pMonStatsTxt->wAiParam[2][nDifficulty];
    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_000000014049AA80, 1);
    if (nState > 1)
    {
        if (tArgs.pResult || ((unsigned int)pAiTickParam->nTargetDistance < 6 && AI_RollPercentage(pUnit) < 15))
        {
            pAiControl->dwAiParam[0] = 1;
            nState = 1;
            goto RestoreTarget;
        }
        sub_000000014049A5E0(pGame, pUnit);
        const int nX = CLIENTS_GetUnitX(pUnit);
        const int nY = CLIENTS_GetUnitY(pUnit);
        if (pAiControl->dwAiParam[1] && pAiControl->dwAiParam[2] && sub_0000000140413400(pUnit, pAiControl->dwAiParam[1], pAiControl->dwAiParam[2]) > 1)
        {
            D2CoordStrc tCoord;
            tCoord.nX = pAiControl->dwAiParam[1];
            tCoord.nY = pAiControl->dwAiParam[2];
            if (pTarget && COLLISION_GetFreeCoordinates(UNITS_GetRoom(pTarget), &tCoord, UNITS_GetUnitSizeX(pUnit), 0xFFFF, 1) || COLLISION_GetFreeCoordinates(UNITS_GetRoom(pUnit), &tCoord, UNITS_GetUnitSizeX(pUnit), 0xFFFF, 1))
            {
                pAiControl->dwAiParam[1] = tCoord.nX;
                pAiControl->dwAiParam[2] = tCoord.nY;
            }
            --pAiControl->dwAiParam[0];
            AITACTICS_SetAiParam(pUnit, 7, 0, 0);
            sub_000000014042D4A0(pGame, pUnit, pAiControl->dwAiParam[1], pAiControl->dwAiParam[2]);
            AITACTICS_Idle(pGame, pUnit, 12);
            return;
        }
        const int nRadius = nState + 8;
        const int nTargetX = CLIENTS_GetUnitX(pTarget);
        int nMoveX = nTargetX - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);
        const int nTargetY = CLIENTS_GetUnitY(pTarget);
        int nMoveY = nTargetY - nRadius + SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * nRadius);
        int nThreshold = 2 * (nState + 8);
        nThreshold = nThreshold < 12 ? 12 : nThreshold;
        nThreshold = nThreshold > 36 ? 36 : nThreshold;
        while ((int)sub_0000000140413400(pUnit, nMoveX, nMoveY) < nThreshold)
        {
            if (nMoveX < nX)
                --nMoveX;
            else if (nMoveX > nX)
                ++nMoveX;
            if (nMoveY < nY)
                --nMoveY;
            else if (nMoveY > nY)
                ++nMoveY;
            if (nMoveX == nX && nMoveY == nY)
            {
                ++nMoveX;
                ++nMoveY;
            }
        }
        pAiControl->dwAiParam[1] = nMoveX;
        pAiControl->dwAiParam[2] = nMoveY;
        AITACTICS_SetAiParam(pUnit, 7, 0, 0);
        sub_000000014042D4A0(pGame, pUnit, nMoveX, nMoveY);
        AITACTICS_Idle(pGame, pUnit, 12);
        --pAiControl->dwAiParam[0];
        return;
    }
    else if (nState >= 1)
    {
    RestoreTarget:
        if (AITHINK_TryRestoreGroundCollision(pGame, pUnit))
        {
            sub_000000014042D620(pGame, pUnit, pTarget, 9, 2, 3);
            AITACTICS_Idle(pGame, pUnit, 12);
            pAiControl->dwAiParam[0] = -1;
            return;
        }
        pAiControl->dwAiParam[0] = 8;
        AITACTICS_Idle(pGame, pUnit, 12);
    }
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            sub_000000014042C680((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    if (nState != -1 && !(AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[4][nDifficulty]))
    {
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[3][nDifficulty])
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 0);
    else
        sub_000000014042D620(pGame, pUnit, pTarget, 2, 9, 0);
    pAiControl->dwAiParam[0] = 0;
    AITACTICS_Idle(pGame, pUnit, 12);
}
