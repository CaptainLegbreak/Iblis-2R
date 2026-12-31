#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
    char unk0x107[0x170 - 0x107];
    int dwGameFrame;                        // 0x170
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0xA8 - 0x20];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2LvlWarpTxt
{
    char unk0x00[0x40];
    int nExitWalkX;                         // 0x40
    int nExitWalkY;                         // 0x44
};
struct D2SkillsTxt_14032ACD0
{
    char unk0x00[0x24];
    unsigned char nFlags;                   // 0x24
};
struct D2SkillStrc
{
    D2SkillsTxt_14032ACD0* pSkillsTxt;      // 0x00
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x100 - 0x40];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x160 - 0x108];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x178 - 0x168];
    int cachedType;                         // 0x178
    int cachedKind;                         // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
// noalias (non-original): the link knew that neither keeps the addresses it gets
__declspec(noalias) D2ActiveRoomStrc* sub_000000014029DD30(unsigned char nVersion, D2DrlgRoomStrc* pRoom, int nClassId, int* pTileId, D2LvlWarpTxt** ppWarp);   // 0x000000014029DD30
// iblis: differs the same object under the type this unit uses
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int nArg7, int nMaxDistance, int nArg9);   // 0x0000000140265040
// iblis: differs the same object under the type this unit uses
int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
int sub_0000000140320B50(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nSourceLevel, int nTargetLevel);   // 0x0000000140320B50
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014032EF00
// iblis: differs the same object under the type this unit uses
int sub_0000000140334450(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, void* pArg4, int nArg5);   // 0x0000000140334450
// iblis: differs the same object under the type this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void sub_0000000140334AA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x0000000140334AA0
// iblis: differs the same object under the type this unit uses
int sub_000000014023A4B0(D2UnitStrc* pUnit);   // 0x000000014023A4B0
// The packet number (0x0D in the Debug build) is never read and the link dropped it; an empty object stands for it.
struct Unused {};
void sub_000000014030E370(D2ClientStrc* pClient, Unused tUnused, unsigned char nUnitType, int nUnitId, unsigned char n6, unsigned short nX, unsigned short nY, unsigned char nB, unsigned char nLife);   // 0x000000014030E370
// iblis: differs the same object under the type this unit uses

__forceinline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1; if (pUnit) nClassId = pUnit->dwClassId; return nClassId;
}
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    }
    if (pUnit->pPath)
        return pUnit->pPath->nXPos;
    return 0;
}
__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    }
    if (pUnit->pPath)
        return pUnit->pPath->nYPos;
    return 0;
}
__forceinline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->width = sub_0000000140237600(pUnit);
        pUnit->height = sub_00000001402376B0(pUnit);
    }
    return pUnit->width;
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    int nLevelId = 0;
    if (pRoom)
        nLevelId = pRoom->data->pLevel->nLevelId;
    return nLevelId;

}
__forceinline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer->dwUnitType == 0) return pPlayer->pPlayerData->pClient; return nullptr;
}
// The tile unit that a warp leads to, and the warp's record.
__forceinline D2UnitStrc* DUNGEON_GetWarpDestination(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nClassId, D2LvlWarpTxt** ppWarp)
{
    D2_ASSERT(pRoom);
    int nTileId;
    D2ActiveRoomStrc* pTarget = sub_000000014029DD30(nVersion, pRoom->data, nClassId, &nTileId, ppWarp);
    D2_ASSERT(pTarget);
    for (D2UnitStrc* pUnit = pTarget->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
    {
        if (pUnit->dwUnitType == 5 && pUnit->dwClassId == nTileId)
            return pUnit;
    }
    return nullptr;
}
__forceinline bool SUNIT_IsUsingSkill(D2UnitStrc* pUnit)
{
    switch (pUnit->mode)
    {
    case 4:
    case 9:
    case 19:
        return true;
    case 13:
        return pUnit->pSkills && pUnit->pSkills->pUsedSkill && pUnit->pSkills->pUsedSkill->pSkillsTxt
            && (pUnit->pSkills->pUsedSkill->pSkillsTxt->nFlags & 0x10);
    }
    return false;
}
__forceinline void PLRMODE_ChangeMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    if (sub_0000000140334450(pGame, pUnit, nMode, nullptr, 0))
        return;
    if (SUNIT_IsUsingSkill(pUnit))
        STATLIST_SetUnitStat(pUnit, 183, pGame->dwGameFrame, 0);
    sub_0000000140334AA0(pGame, pUnit, nMode, nX, nY);
}

__forceinline const int& LevelRef(D2ActiveRoomStrc* pRoom) { return pRoom->data->pLevel->nLevelId; }
__forceinline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;

}
__forceinline int SUNIT_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;

}
// Takes a player through a warp: finds the tile at its other end, asks the quests when it leads to one of their levels, puts
// the player beside it and has them walk out of it.
// 0x000000014032ACD0
void sub_000000014032ACD0(D2GameStrc* ptGame, D2UnitStrc* hTarget, D2UnitStrc* pTile)
{
    D2_ASSERT(ptGame);
    D2_ASSERT(hTarget);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTile);
    const int nClassId = UNITS_GetClassId(pTile);
    D2LvlWarpTxt* pWarp;
    D2UnitStrc* pTargetTile = DUNGEON_GetWarpDestination(ptGame->nItemFormat, pRoom, nClassId, &pWarp);
    if (!pTargetTile)
        return;
    D2ActiveRoomStrc* pTargetRoom = UNITS_GetRoom(pTargetTile);
    D2CoordStrc tCoord;
    tCoord.nX = UNITS_GetXPosition(pTargetTile);
    tCoord.nY = UNITS_GetYPosition(pTargetTile);
    D2_ASSERT((unsigned int)hTarget->dwUnitType <= 0);
    D2ActiveRoomStrc* pFreeRoom = COLLISION_GetFreeCoordinatesImpl(pTargetRoom, &tCoord, nullptr, UNITS_GetUnitSizeX(hTarget), 0x1C09, 0x1C09, 1, 50, 1);
    if (!pFreeRoom)
        return;
    const int nSourceLevel = DUNGEON_GetLevelIdFromRoom(pRoom); const int nTargetLevel = DUNGEON_GetLevelIdFromRoom(pFreeRoom);
    if (nTargetLevel == 0x49 || nTargetLevel == 0x80 || nTargetLevel == 0x84 || nTargetLevel == 0x76 || nTargetLevel == 0x64)
    {
        if (sub_0000000140320B50(ptGame, hTarget, nSourceLevel, nTargetLevel))
            return;
    }
    int nX = tCoord.nX;
    int nY = tCoord.nY;
    if (!SUNIT_TeleportUnit(ptGame, hTarget, pTargetRoom, nX, nY, 0, 0))
        return;
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(hTarget);
    nX += pWarp->nExitWalkX;
    nY += pWarp->nExitWalkY;
    PLRMODE_ChangeMode(ptGame, hTarget, 2, nX, nY);
    
    const unsigned char nLife = (unsigned char)sub_000000014023A4B0(hTarget);
    const int nUnitId = SUNIT_GetUnitId(hTarget);
    const unsigned char nUnitType = (unsigned char)UNITS_GetUnitType(hTarget);
    sub_000000014030E370(pClient, Unused(), nUnitType, nUnitId, 1, (unsigned short)nX, (unsigned short)nY, 0, nLife);
}
