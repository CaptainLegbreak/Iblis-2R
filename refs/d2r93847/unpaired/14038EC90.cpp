// 0x000000014038EC90  Source/D2Common/Units/UnitRoom.cpp
// Adapted from Iblis-Codex UNITROOM_AddUnitToRoomEx, UNITROOM_CanAddUnitToRoom and UNITROOM_RefreshUnit (1.14d
// UnitRoom.cpp), all three inlined here as in the original. D2R checks the unit's position against the room through
// 0x1402F0680 (the room coordinates are still fetched), reads the position through CmnAccess.h's inline accessors and
// links the unit into the room's unit list (+0x160) and update list (+0x150).
#include "D2Assert.h"

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

// the message assert of the verified 0x14033D1A0
#define D2_ASSERT_MSG(expr, msg) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessage(&site, msg); }()) __debugbreak(); } } while (0)

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
    unsigned char pad0040[0xE4];
    unsigned int dwUpdateFlags;                          // +0x124
    unsigned char pad0128[0x28];
    D2UnitStrc* pChangeNextUnit;                       // +0x150
    unsigned char pad0158[0x8];
    D2UnitStrc* ptRoomNext;                             // +0x160
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;
    int nSubtileY;
    int nSubtileWidth;
    int nSubtileHeight;
    int nTileXPos;
    int nTileYPos;
    int nTileWidth;
    int nTileHeight;
};

void sub_00000001402EFB40(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords);   // 0x00000001402EFB40
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int sub_00000001402F0680(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001402F0680
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
D2UnitStrc** DUNGEON_GetUnitListFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402E8070
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int D2Common_10084(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0670
D2UnitStrc** DUNGEON_GetUnitUpdateListFromRoom(D2ActiveRoomStrc* pRoom, int bUpdate);   // 0x00000001402EFDA0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x00000001402F4190
void sub_00000001402F0380(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0380

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITROOM_CanAddUnitToRoom(int bAssertIfPresent, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
    D2DrlgCoordsStrc tRoomCoords;
    sub_00000001402EFB40(pRoom, &tRoomCoords);

    const int nX = UNITS_GetClientX(pUnit);
    const int nY = UNITS_GetClientY(pUnit);
#line 45 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(sub_00000001402F0680(pRoom, nX, nY));

    for (D2UnitStrc* i = sub_00000001402EFD90_GetFirstUnit(pRoom); i; i = sub_000000014034B4A0_GetRoomNext(i))
    {
        if (pUnit == i)
        {
            if (!bAssertIfPresent)
            {
                return 0;
            }
#line 60 "D2Common\\src\\Units\\UnitRoom.cpp"
            D2_ASSERT_MSG(pUnit != i, "Unit being added to a room it is already in");
        }
    }
    return 1;
}

static __forceinline void UNITROOM_RefreshUnit(D2UnitStrc* pUnit)
{
#line 125 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(pUnit);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom && !D2Common_10084(pRoom) && !(pUnit->dwUpdateFlags & 0x2000))
    {
        pUnit->dwUpdateFlags |= 0x2000;

        D2UnitStrc** ppUnitFirst = DUNGEON_GetUnitUpdateListFromRoom(pRoom, 1);
#line 144 "D2Common\\src\\Units\\UnitRoom.cpp"
        D2_ASSERT(ppUnitFirst);
        pUnit->pChangeNextUnit = *ppUnitFirst;
        *ppUnitFirst = pUnit;
    }
}

// 0x000000014038EC90
int UNITROOM_AddUnitToRoomEx(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
#line 73 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(pUnit);
#line 74 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(pRoom);
#line 82 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(UNITROOM_CanAddUnitToRoom(1, pUnit, pRoom));

    D2UnitStrc** ppUnitFirst = DUNGEON_GetUnitListFromRoom(pRoom);
#line 89 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(ppUnitFirst);
    pUnit->ptRoomNext = *ppUnitFirst;
    *ppUnitFirst = pUnit;

    UNITROOM_RefreshUnit(pUnit);

    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        sub_00000001402F0380(pRoom);
        break;
    case 1:
        if (STATLIST_GetUnitAlignment(pUnit) == 2)
        {
            sub_00000001402F0380(pRoom);
        }
        break;
    }
    return 1;
}
