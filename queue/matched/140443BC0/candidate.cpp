#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
    char unk0x174[0x20BC];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xB10];
    unsigned int aStates[8];            // 0xB30
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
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
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x24];
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;                   // 0x28
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x28];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x8];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x000000014038C4A0

__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}

struct D2MonStatsTxt
{
    char unk0x00[0x68];
    short nVelocity;                        // 0x68
    short nRun;                             // 0x6A
    char unk0x6C[0x24];
    short nAiParam1[3];                     // 0x90
    short nAiParam2[3];                     // 0x96
    short nAiParam3[3];                     // 0x9C
    short nAiParam4[3];                     // 0xA2
    short nAiParam5[3];                     // 0xA8
    char unk0xAE[0x116];
    short nSkill1;                          // 0x1C4
    short nSkill2;                          // 0x1C6
    char unk0x1C8[0xC];
    unsigned char nSkill1Mode;              // 0x1D4
    unsigned char nSkill2Mode;              // 0x1D5
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x3C
};
// The callee's own verified body, so that the registers it leaves alone are known to the caller.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_00000001403BACE0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001403BACE0
int AIUTIL_HasClearApproachToTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403BB0D0
// Not in the original source: the link saw that this search keeps none of the addresses it gets.
__declspec(noalias) D2UnitStrc* AIUTIL_FindAiTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x00000001403BC8A0
int sub_00000001403D44E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x00000001403D44E0
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
void sub_00000001403D48B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D48B0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the image moves the third argument as a 64-bit pointer here; the units that declare it int pass a constant 0
int sub_0000000140464BF0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nArg4, int nArg5, int nVelocity, unsigned char nArg7);   // 0x0000000140464BF0

struct UnitEvent
{
    unsigned char type;                    // 0x00
    char unk0x01[0x37];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct D2LevelRecordStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelRecordStrc* pLevel;              // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
struct Game;
struct Unit;
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int type, unsigned int nFrame, int nParam, int nExtra, int nFlags);   // 0x00000001402EC310
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110
int sub_00000001403D5850(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x00000001403D5850
int sub_00000001404656A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, int nUnused, int nArg7, int nArg8);   // 0x00000001404656A0

__forceinline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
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

__forceinline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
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

__forceinline void EVENT_DeleteEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int type)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == type)
            sub_00000001402EB5B0(pGame, pEvent);
    }
}

int sub_00000001403D4E40(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x00000001403D4E40
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014032EF00
// iblis: differs the callers test eax after the call: it returns whether the unit moved
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return pUnit->pMonsterData ? pUnit->pMonsterData->pPathInfo : nullptr;
    return nullptr;
}

inline void AITACTICS_SetSteps(D2UnitStrc* pUnit, unsigned char nMaxDistance)
{
    MONSTERS_GetPathInfo(pUnit)->nMaxDistance = nMaxDistance;
}

// The turn of a follower that only keeps near its owner: walks up to a target now and then, jumps to the owner when it is far away, and else stands and waits.
// 0x0000000140443BC0
void sub_0000000140443BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit))
    {
        D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
        const int nDifficulty = pAiTickParam->nDifficulty;
        int nValue;            // the distance to the target, then whether to fight it
        int bCombat;
        D2UnitStrc* pTarget = AIUTIL_FindAiTarget(pGame, pUnit, pAiTickParam->pAiControl, &nValue, &bCombat, nDifficulty);
        if (!pTarget || nValue > 24)
            pTarget = nullptr;
        nValue = bCombat;
        if (nValue && pTarget && static_cast<int>(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->nAiParam1[nDifficulty])
        {
            AITACTICS_SetSteps(pUnit, 6);
            if (sub_00000001403D4E40(pGame, pUnit, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget), 6, 0, 4))
                return;
        }
        if (static_cast<int>(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->nAiParam2[nDifficulty])
        {
            pTarget = nullptr;
            nValue = 0;
        }
        const int nOwnerDistance = UNITS_GetDistanceToOtherUnit(pUnit, pOwner);
        if (nOwnerDistance > pMonStatsTxt->nAiParam3[nDifficulty])
        {
            const int nY = UNITS_GetYPosition(pOwner);
            const int nX = UNITS_GetXPosition(pOwner);
            D2ActiveRoomStrc* const pRoom = UNITS_GetRoom(pOwner);
            if (SUNIT_TeleportUnit(pGame, pUnit, pRoom, nX, nY, 0, 0))
            {
                sub_00000001403D47E0(pGame, pUnit, 25);
                return;
            }
        }
        const int nOwnerMode = pOwner->mode;
        if (nOwnerDistance > pMonStatsTxt->nAiParam4[nDifficulty])
        {
            if ((nOwnerMode == 2 || nOwnerMode == 6) && sub_0000000140464BF0(pGame, pOwner, pUnit, 0, 0, 0, 0))
                return;
            if (nOwnerMode == 3 && sub_0000000140464BF0(pGame, pOwner, pUnit, 0, 0, 60, 0))
                return;
        }
        // the callee never reads its sixth argument and the image doesn't set it: what was passed isn't known
        if (sub_00000001404656A0(pGame, pUnit, pTarget, pOwner, nValue, 0, 0, 6))
            return;
        if (pUnit->mode != 1)
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 1, pUnit);
        EVENT_DeleteEvents(pGame, pUnit, 2);
        EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 2, pGame->dwGameFrame + 25, 0, 0, 0);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, 10);
}
