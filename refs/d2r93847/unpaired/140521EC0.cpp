// 0x0000000140521EC0  Source/D2Game/Skills/SkillWar.cpp
// Death Mark (Warlock), server do-function: teleports the caster's pets next to the target position and marks the
// target. Pet iteration, state-list and position-read shapes follow the verified neighbours (0x140520F80,
// 0x14051DE30, 0x14051FAA0); classic interfaces cross-checked against ThePhrozenKeep/D2MOO (MIT).
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StatListStrc;
struct D2ActiveRoomStrc;
struct D2SkillStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x80];
    int nAuraLengthCalc;
    int nRangeCalc;
    unsigned char pad0088[0x1a];
    short nAuraTargetState;
    short aAuraEvents[4];
    short aAuraEventFunctions[4];
    unsigned char pad00B4[0x5e];
    signed char nPetType;
    unsigned char pad0113[0x7d];
    int dwCalc190;
    int dwCalc194;
};

struct D2LevelsTxt
{
    unsigned char pad0000[0xe];
    unsigned char nTeleport;
};

struct D2DeathMarkPetArgs
{
    int nAIParam;
    int nAIValue;
    int nX;
    int nY;
    int nPetsRemaining;
    bool bClearAilments;
    const D2SkillsTxt* pSkillsTxt;
};

struct StateListParams
{
    D2UnitStrc* pCaster;
    D2UnitStrc* pTarget;
    int nSkillId;
    int nSkillLevel;
    int nDuration;
    int nExpireFrame;
    int nFlags;
    int nState;
    void* pCallback;
};

typedef void (*PlayerPetCallback)(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, void* pContext);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet); // 0x00000001402141A0
int sub_00000001402B4420(int nDataSet); // 0x00000001402B4420
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom); // 0x00000001402EFC10
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom); // 0x00000001402F0750
void STATLIST_SetStatIfListIsValid(unsigned char, D2StatListStrc*, int, int, unsigned short); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataSet, int nLevelId); // 0x000000014032C4A0
int sub_00000001403412C0(int nX1, int nY1, int nX2, int nY2); // 0x00000001403412C0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
int GetUnitCastId(D2UnitStrc* pUnit); // 0x000000014034B6C0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit); // 0x000000014034BA40
void sub_000000014034E790(D2UnitStrc* pUnit, int bOn); // 0x000000014034E790
int UNITS_TestCollisionByCoordinates(D2UnitStrc* pUnit, int nX, int nY, int nMask); // 0x0000000140350A20
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY); // 0x0000000140432B70
D2StatListStrc* sub_0000000140433D20(StateListParams* pParams); // 0x0000000140433D20
void sub_0000000140438470(D2GameStrc*, D2UnitStrc*, int, int, int, int, int, const short*, const short*, int); // 0x0000000140438470
int sub_000000014048E460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget); // 0x000000014048E460
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit); // 0x000000014048FE20
void sub_00000001404FF990_ForEachPetType(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pfCallback, void* pContext, bool bSameGroup); // 0x00000001404FF990
void sub_00000001404FFA70_ForEachPet(D2GameStrc* pGame, D2UnitStrc* pPlayer, PlayerPetCallback pfCallback, void* pContext, int nPetType, bool bSameGroup); // 0x00000001404FFA70
void sub_0000000140520930(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, D2DeathMarkPetArgs* pArgs); // 0x0000000140520930
void sub_0000000140574480(D2UnitStrc*, D2StatListStrc*, const D2SkillsTxt*, int, int); // 0x0000000140574480

static __forceinline bool IsPlayerOrMonster(D2UnitStrc* pUnit)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
        return true;
    }
    return false;
}

// 0x0000000140521EC0
int sub_0000000140521EC0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkillsTxt || !pSkill)
        return 0;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;

    sub_000000014034E790(pUnit, 1);

    const int nPetCount = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxt->dwCalc194, nSkillId, nSkillLevel);
    if (nPetCount <= 0)
        return 0;

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
        return 0;

    if (sub_00000001402F0750(UNITS_GetRoom(pUnit)))
        return 0;

    const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxt->nRangeCalc, nSkillId, nSkillLevel)
        * sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxt->nRangeCalc, nSkillId, nSkillLevel);

    if ([pUnit, nY, nX, nRange]() -> bool
    {
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit);
        int nUnitY;
        switch (static_cast<int>(pUnit->dwUnitType))
        {
        case 2:
        case 4:
        case 5:
            nUnitY = pUnit->pStaticPath->nY;
            break;
        default:
            nUnitY = pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
            break;
        }

        int nUnitX;
        switch (pUnit->dwUnitType)
        {
        case 2:
        case 4:
        case 5:
            nUnitX = pUnit->pStaticPath->nX;
            break;
        default:
            nUnitX = pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
            break;
        }

            return sub_00000001403412C0(nUnitX, nUnitY, nX, nY) > nRange;

    }())
        return 0;

    D2LevelsTxt* pLevelsTxt = DATATBLS_GetLevelsTxtRecord(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom));
    if (!pLevelsTxt || !pLevelsTxt->nTeleport)
        return 0;

    if (pLevelsTxt->nTeleport == 2 && UNITS_TestCollisionByCoordinates(pUnit, nX, nY, 0x1804))
        return 0;

    int nAIParam = 0;
    int nTargetId;
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget && (!IsPlayerOrMonster(pTarget) || !sub_000000014048E460(pGame, pUnit, pTarget)
        || sub_00000001402F0750(UNITS_GetRoom(pTarget))))
        pTarget = nullptr;

    if (pTarget)
    {
        switch (UNITS_GetUnitType(pTarget))
        {
        case 0:
            nAIParam = 1;
            break;
        case 1:
            nAIParam = 2;
            break;
        }
#line 374 "D2Game\\src\\Skills\\SkillWar.cpp"
        nTargetId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    }
    else
    {
        nTargetId = -1;
    }

    D2DeathMarkPetArgs tArgs;
    tArgs.nAIValue = nTargetId;
    tArgs.nX = nX;
    tArgs.nY = nY;
    tArgs.nPetsRemaining = nPetCount;
    tArgs.nAIParam = nAIParam;
    tArgs.bClearAilments = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxt->dwCalc190, nSkillId, nSkillLevel) != 0;
    tArgs.pSkillsTxt = pSkillsTxt;

    const int nPetType = pSkillsTxt->nPetType;
    if (nPetType > 0 && nPetType < sub_00000001402B4420(pGame->nDataSet))
        sub_00000001404FFA70_ForEachPet(pGame, pUnit, reinterpret_cast<PlayerPetCallback>(sub_0000000140520930), &tArgs, nPetType, true);
    else
        sub_00000001404FF990_ForEachPetType(pGame, pUnit, reinterpret_cast<void*>(sub_0000000140520930), &tArgs, false);

    if (pTarget && pSkillsTxt->nAuraTargetState >= 0 && pSkillsTxt->nAuraTargetState < sub_00000001402141A0(pGame->nDataSet)
        && tArgs.nPetsRemaining < nPetCount)
    {
        const int nCastId = GetUnitCastId(pUnit);
        StateListParams tParams;
        tParams.pCallback = nullptr;
        tParams.pCaster = pUnit;
        tParams.pTarget = pTarget;
        tParams.nSkillId = nSkillId;
        tParams.nSkillLevel = nSkillLevel;
        tParams.nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxt->nAuraLengthCalc, nSkillId, nSkillLevel);
        tParams.nExpireFrame = -1;
        tParams.nFlags = 0;
        tParams.nState = pSkillsTxt->nAuraTargetState;
        D2StatListStrc* pList = sub_0000000140433D20(&tParams);
        if (!pList)
            return 0;

        sub_0000000140574480(pUnit, pList, pSkillsTxt, nSkillId, nSkillLevel);
        sub_0000000140438470(pGame, pUnit, nSkillId, nSkillLevel, nCastId, 1,
            pSkillsTxt->nAuraTargetState, pSkillsTxt->aAuraEvents, pSkillsTxt->aAuraEventFunctions, 4);
        STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x15e, nSkillId, 0);
        STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0x15f, nSkillLevel, 0);
        STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, 0xca, nCastId, 0);
    }

    return 1;
}
