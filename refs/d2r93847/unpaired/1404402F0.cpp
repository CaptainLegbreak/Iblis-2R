// Based on Iblis-Codex ITEMS_DropPlayerEar (Items.cpp) and D2MOO (MIT).
// D2R asserts the player and the ear record, and drops the ear at a free spot found from two subtiles beside the
// player (x + 2, y + 3, when that is in a room), searching a 3x3 area in games flagged at +0x124 (else 1x1).

struct D2GameStrc
{
    unsigned char pad0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    unsigned char pad0x107[0x1D];
    int bExpansion;                                  // +0x124
};

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2ItemsTxt;

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

#define D2_BC_ASSERT(expr, text) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
const D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned int nDataSet, unsigned int nCode, int* pItemId);   // 0x0000000140314070
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithMaskPair(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pFrom, int nSize, int nMask, int nMoveMask, int nStep);   // 0x00000001403632F0
// iblis: differs the third argument is a coordinate pointer here (lea r8 of the unit coordinates); the verified definition, a thunk, only passes it on as an int
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2UnitStrc* sub_000000014043D530(D2UnitStrc* pOwner, int nItemId, D2GameStrc* pGame, int nMode, int nQuality, int a6, int a7, int nLevel, int a9, int a10, int a11);   // 0x000000014043D530
void D2GAME_DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014043DD00

static __forceinline D2ActiveRoomStrc* ITEMS_FindDropSpace(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pResult)
{
    const int nSize = pGame->bExpansion == 0 ? 1 : 3;
    const int nX = pCoords->nX + 2;
    const int nY = pCoords->nY + 3;
    if (COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
    {
        pResult->nX = nX;
        pResult->nY = nY;
    }
    else
    {
        *pResult = *pCoords;
    }

    return COLLISION_FindFreeSpotWithMaskPair(pRoom, pResult, pCoords, nSize, 0x3E01, 0x801, 1);
}

// 0x00000001404402F0
void ITEMS_DropPlayerEar(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
#line 3674 "D2Game\\src\\Items\\Items.cpp"
    D2_BC_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 0, "hPlayer && UnitGetType(hPlayer) == UNIT_PLAYER");
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
    {
        return;
    }

    int nItemId;
    const D2ItemsTxt* ptItem = DATATBLS_GetItemRecordFromItemCode(pGame->nDataSet, ' rae', &nItemId);
#line 3681 "D2Game\\src\\Items\\Items.cpp"
    D2_BC_ASSERT(ptItem, "ptItem");
    if (!ptItem)
    {
        return;
    }

    D2CoordStrc tUnitCoords;
    D2CoordStrc tCoords;
    UNITS_GetCoords(pUnit, &tUnitCoords);
    D2ActiveRoomStrc* pDropRoom = ITEMS_FindDropSpace(pGame, UNITS_GetRoom(pUnit), &tUnitCoords, &tCoords);
    if (!pDropRoom)
    {
        return;
    }

    D2UnitStrc* pItem = sub_000000014043D530(pUnit, nItemId, pGame, 4, 2, 1, 1, STATLIST_UnitGetStatValue(pUnit, 12, 0), 0, 0, 0);
    if (pItem)
    {
        D2GAME_DropItem(pGame, nullptr, pItem, pDropRoom, tCoords.nX, tCoords.nY);
    }
}
