#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2PathStrc
{
    unsigned short nPrecX;                  // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nPrecY;                  // 0x04
    unsigned short nY;                      // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2PlayerDataStrc
{
    char unk0x00[0xA4];
    int nPortalId;                          // 0xA4
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    unsigned char nAct;                     // 0x18
    char unk0x19[0x1F];
    D2PathStrc* pPath;                      // 0x38
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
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
    D2DrlgRoomStrc* data;              // 0x18
};
struct D2DrlgActStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x89];
    D2DrlgActStrc** actII;                   // 0x190
};
struct D2ActInfoStrc
{
    int nTownLevelId;                       // 0x00
    char unk0x04[0x88];
};
struct D2DataTablesStrc
{
    char unk0x00[0x100];
    D2ActInfoStrc* pActInfo;                // 0x100
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pOther;                           // 0x08
};
struct Record14029FB60
{
    char unk0x00[0x184];
    int nField184;                          // 0x184
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Record14029FB60* sub_0000000140257E10(unsigned char nVersion, int nLevelId);   // 0x0000000140257E10
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
// noalias: the link had this function's body and knew what it can touch
// noalias (non-original), as in 0x00000001401F75B0 and 0x0000000140320400: the link had these bodies and saw the locals' addresses are not kept.
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int nArg7, int nMaxDistance, int nArg9);   // 0x0000000140265040
// iblis: differs the same object under the type this unit uses
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) int sub_0000000140320400(D2GameStrc* pGame, D2CoordStrc* pCoord, int nLevelId, D2ActiveRoomStrc** ppRoom);   // 0x0000000140320400
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) D2ActiveRoomStrc* sub_00000001401F75B0(unsigned char nVersion, D2DrlgActStrc* actII, int nLevel, int nTileCalc, int* pX, int* pY, int nSize);   // 0x00000001401F75B0
// iblis: differs the same object under the type this unit uses
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppPortal, int nObjectId, int nUnused, int bPermanent);   // 0x0000000140368700

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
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
    }
    return 0;
}
__forceinline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline int DUNGEON_GetTownLevelIdFromActNo(unsigned char nVersion, unsigned char nAct)
{
    return DATATBLS_GetTables(nVersion)->pActInfo[nAct].nTownLevelId;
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
            return pUnit->pPath->nX;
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
            return pUnit->pPath->nY;
        return 0;
    }
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
inline int SUNIT_GetUnitId(D2UnitStrc* pUnit)
{
    int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->dwUnitId;
    return nUnitId;

}
inline unsigned char GAME_GetVersion(D2GameStrc* pGame) { return pGame->nVersion; }
inline D2DrlgActStrc* GAME_GetAct(D2GameStrc* pGame, unsigned char nAct) { return pGame->actII[nAct]; }
__forceinline D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesWithField(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int bAllowNeighborRooms)
{
    return COLLISION_GetFreeCoordinatesImpl(pRoom, pCoord, pField, nSize, nMask, nFieldMask, bAllowNeighborRooms, 50, 1);
}
__forceinline D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesWithDistance(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, unsigned int nMask, int nStep)
{
    return COLLISION_GetFreeCoordinatesImpl(pRoom, pCoord, nullptr, nSize, nMask, nMask, 0, 50, nStep);
}
__forceinline int CREATEPORTAL(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppPortal, int nObjectId, int nUnused, int bPermanent)
{
    return D2GAME_CreatePortalObject(pGame, pUnit, pRoom, nX, nY, nDestLevel, ppPortal, nObjectId, nUnused, bPermanent);
}
// Opens a town portal beside the player: a free spot here, one in the act's town, and the pair of portals between them.
// 0x00000001402D2E50
bool sub_00000001402D2E50(D2GameStrc* pGameArg, D2UnitStrc* pUnit)
{
    D2GameStrc* const& pGame = pGameArg;   // non-original: only keeps the argument's home slot from being shared with a local

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
    Record14029FB60* pLevelsTxt = sub_0000000140257E10(GAME_GetVersion(pGame), nLevelId);
    if (!pLevelsTxt)
        return false;
    if (DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)) || pLevelsTxt->nField184)
        return false;
    D2CoordStrc tCoord;
    tCoord.nX = CLIENTS_GetUnitX(pUnit);
    tCoord.nY = CLIENTS_GetUnitY(pUnit);
    D2ActiveRoomStrc* pRoom = COLLISION_GetFreeCoordinatesWithField(UNITS_GetRoom(pUnit), &tCoord, &tCoord, 3, 0x3E01, 0xC01, 0);
    if (!pRoom || DUNGEON_IsRoomInTown(pRoom) || pLevelsTxt->nField184)
        return false;
    const unsigned char nAct = DATATBLS_GetActFromLevel(GAME_GetVersion(pGame), DUNGEON_GetLevelIdFromRoom(pRoom));
    D2ActiveRoomStrc* pTownRoom = nullptr;
    sub_0000000140320400(pGame, &tCoord, DUNGEON_GetTownLevelIdFromActNo(GAME_GetVersion(pGame), nAct), &pTownRoom);
    if (!pTownRoom)
    {
        const int nTownId = DUNGEON_GetTownLevelIdFromActNo(GAME_GetVersion(pGame), nAct);
        D2DrlgActStrc* actII = GAME_GetAct(pGame, nAct);
        pTownRoom = sub_00000001401F75B0(GAME_GetVersion(pGame), actII, nTownId, 11, &tCoord.nX, &tCoord.nY, 3);
    }
    if (!pTownRoom)
        return false;
    D2ActiveRoomStrc* pFreeRoom = COLLISION_GetFreeCoordinatesWithDistance(pTownRoom, &tCoord, 3, 0xBE11, 5);
    if (pFreeRoom)
        pTownRoom = pFreeRoom;
    if (!DUNGEON_IsRoomInTown(pTownRoom))
        return false;
    D2UnitStrc* pPortal = nullptr;
    if (CREATEPORTAL(pGame, pUnit, UNITS_GetRoom(pUnit), CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), DUNGEON_GetTownLevelIdFromActNo(GAME_GetVersion(pGame), pUnit->nAct), &pPortal, 59, 0, 0))
    {
        const int nPortalId = SUNIT_GetUnitId(pPortal);
        UNITS_GetPlayerData(pUnit)->nPortalId = nPortalId;
        return true;
    }
    return false;

}
