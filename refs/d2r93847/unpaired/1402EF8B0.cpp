// 0x00000001402EF8B0  D2Common\src\Dungeon\Dungeon.cpp
// From D2MOO's DUNGEON_FindActSpawnLocationEx (D2Common/src/D2Dungeon.cpp, 1.14d 0x0061B060). The brief's
// Codex pairing (UNITS_GetUnitSizeX) is not this function. D2R takes an extra first argument that it
// passes to the level-entry finder, asserts the free-coordinate search, and returns the room that holds
// the position.
#include "D2Assert.h"

// D2R's assert with a message: the record holds the stringized message, the reporter gets the message as format.
bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

#define D2_ASSERT_MSG(expr, msg) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessage(&site, msg); }()) __debugbreak(); } } while (0)

struct D2DrlgStrc;
struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;
    int nY;
};
struct D2DrlgActStrc
{
    unsigned char unk0x00[0x70];
    D2DrlgStrc* pDrlg;
};

D2ActiveRoomStrc* sub_00000001403DA650(void* pArg, D2DrlgStrc* pDrlg, int nLevelId, int nTileIndex, int* pX, int* pY);   // 0x00000001403DA650
void DUNGEON_GameTileToSubtileCoords(int* pX, int* pY);   // 0x0000000140334ED0
D2ActiveRoomStrc* COLLISION_GetFreeCoordinates(D2ActiveRoomStrc* pRoom, D2CoordStrc* pSpawnPoint, int nUnitSize, unsigned int nMask, int bOnlyCheckSpecialArea);   // 0x0000000140362F90
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0

// 0x00000001402EF8B0
D2ActiveRoomStrc* DUNGEON_FindActSpawnLocationEx(void* pArg, D2DrlgActStrc* pAct, int nLevelId, int nTileIndex, int* pX, int* pY, int nUnitSize)
{
    int nX = 0;
    int nY = 0;
    D2ActiveRoomStrc* pRoom = sub_00000001403DA650(pArg, pAct->pDrlg, nLevelId, nTileIndex, &nX, &nY);
    if (pRoom)
    {
        DUNGEON_GameTileToSubtileCoords(&nX, &nY);

        D2CoordStrc pCoord;
        pCoord.nX = nX + 3;
        pCoord.nY = nY + 3;
#line 585 "D2Common\\src\\Dungeon\\Dungeon.cpp"
        D2_ASSERT_MSG(COLLISION_GetFreeCoordinates(pRoom, &pCoord, nUnitSize, 0x1C09, 0), "Unable to find spawn location for act start");

        *pX = pCoord.nX;
        *pY = pCoord.nY;
        return COLLISION_GetRoomBySubTileCoordinates(pRoom, *pX, *pY);
    }

    return nullptr;
}
