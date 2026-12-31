#include "D2Assert.h"

struct D2GameStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nPosX;                   // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char p00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char p04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pSource, D2ActiveRoomStrc* pRoom, int nX, int nY, int nLevelId, D2UnitStrc** ppObject, int nObjectId, int nArg9, int nArg10);   // 0x0000000140368700

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tGameCoords;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->nPosX;
            pCoord->nY = pUnit->pDynamicPath->nPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

// ACT1Q6_UnitIterate_CreatePortalToTown (1.14d 0x00596490): opens a portal to the Rogue Encampment beside a player who stands in the
// Catacombs' fourth level.
// 0x00000001403D3160
int sub_00000001403D3160(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || pRoom->data->pLevel->nLevelId != 37)
        return 0;
    D2CoordStrc tCoord;
    D2CoordStrc* pCoord = &tCoord;
    UNITS_GetCoords(pUnit, pCoord);
    D2GAME_CreatePortalObject(pGame, pUnit, pRoom, pCoord->nX, pCoord->nY, 1, nullptr, 59, 0, 0);
    return 1;
}
