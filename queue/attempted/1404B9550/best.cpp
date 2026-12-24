// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2PlayerDataStrc
{
    char unk0x00[0x1C0];
    int nReturnX;                           // 0x1C0
    int nReturnY;                           // 0x1C4
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc;
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2AiPetParamsStrc
{
    int unk0x00;
    int nLeash;                             // 0x04
    int unk0x08;
    int nForceMove;                         // 0x0C
};
struct D2LevelIdRecordStrc
{
    char unk0x00[0x28];
    int nLevelId;                           // 0x28
};
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
bool sub_000000014037ABB0(D2UnitStrc* pUnit);   // 0x000000014037ABB0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2LevelIdRecordStrc* sub_00000001402E72C0(D2DrlgRoomStrc* data, int nX, int nY);   // 0x00000001402E72C0
// iblis: differs the same object under the type this unit uses
bool sub_00000001404B8BB0(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, int nMode, D2AiPetParamsStrc* pParams);   // 0x00000001404B8BB0

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline D2LevelIdRecordStrc* DRLG_GetLevelRecord(D2DrlgRoomStrc* data, int nX, int nY)
{
    return sub_00000001402E72C0(data, nX / 5, nY / 5);
}

__forceinline int DUNGEON_GetLevelIdFromCoords(D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ActiveRoomStrc* pActiveRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pActiveRoom)
        return 0;
    D2LevelIdRecordStrc* pRecord = DRLG_GetLevelRecord(pActiveRoom->data, nX, nY);
    return pRecord ? pRecord->nLevelId : -1;
}

__forceinline int UNITS_GetLevelId(D2UnitStrc* pUnit)
{
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    return DUNGEON_GetLevelIdFromCoords(pRoom, nX, nY);
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 0 ? pUnit->pPlayerData : nullptr;
}

inline int AITACTICS_GetDistance(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pTarget);
    return sub_0000000140413030(pUnit, nX, nY);
}

inline int AITACTICS_GetReturnDistance(D2UnitStrc* pUnit, D2PlayerDataStrc* pPlayerData)
{
    // the original reads the x before it sets up the other arguments
    const int nX = *const_cast<const volatile int*>(&pPlayerData->nReturnX);
    return sub_0000000140413030(pUnit, nX, pPlayerData->nReturnY);
}

// Picks how a pet follows its owner, by its distance and level, and moves it.
// 0x00000001404B9550
bool AIPET_FollowOwner(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, D2AiPetParamsStrc* pParams)
{
    if (!pMonster)
        return false;
    int nMode = 2;
    if (pOwner)
    {
        const int nDistance = AITACTICS_GetDistance(pMonster, pOwner);
        const bool bStayClose = sub_000000014037ABB0(pOwner);
        const int nOwnerLevel = UNITS_GetLevelId(pOwner);
        const int nMonsterLevel = UNITS_GetLevelId(pMonster);
        D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pOwner);
        if (nDistance > pParams->nLeash)
            nMode = 3;
        else if (nDistance > 100)
            nMode = 1;
        else if (nOwnerLevel != nMonsterLevel)
            nMode = 1;
        else if (bStayClose)
            nMode = 0;
        else if (pPlayerData && AITACTICS_GetReturnDistance(pMonster, pPlayerData) < 36)
            nMode = 4;
        else if (nDistance <= 4)
            nMode = 5;
    }
    if (pParams->nForceMove <= 0 && nMode == 2)
        return false;
    return sub_00000001404B8BB0(pGame, pMonster, pOwner, nMode, pParams);
}
