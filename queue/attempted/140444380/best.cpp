#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2GameStrc;
struct Unit_1402516B0
{
    int type;                               // 0x000
    int id;                                 // 0x004
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2DrlgCoordsStrc tCoords;               // 0x80
};

D2ActiveRoomStrc* UNITS_GetRoom(Unit_1402516B0* pUnit);   // 0x0000000140237CA0
void sub_00000001402516B0(Unit_1402516B0* pUnit, int* pX, int* pY);   // 0x00000001402516B0
int sub_0000000140332430(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, short nObject);   // 0x0000000140332430

inline int UNITS_GetClassId(Unit_1402516B0* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

// 0x0000000140444380
int sub_0000000140444380(D2GameStrc* pGame, Unit_1402516B0* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    D2DrlgCoordsStrc tCoords = pRoom->tCoords;
    int nOffsetX = 0;
    int nOffsetY = 0;
    sub_00000001402516B0(pUnit, &nOffsetX, &nOffsetY);
    nOffsetX = -nOffsetX;
    nOffsetY = -nOffsetY;
    int nObject = UNITS_GetClassId(pUnit) - 0x13;
    int nResult = 0;
    for (int i = 0; !nResult && i < 3; ++i)
    {
        tCoords.nSubtileX += tCoords.nSubtileWidth * nOffsetX;
        tCoords.nSubtileY += tCoords.nSubtileHeight * nOffsetY;
        nResult = sub_0000000140332430(pGame, pRoom, tCoords.nSubtileX, tCoords.nSubtileY, nObject);
    }
    return nResult;
}
