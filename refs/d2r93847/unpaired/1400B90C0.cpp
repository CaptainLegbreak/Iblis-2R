// 0x00000001400B90C0  (D2Client debug draw)
// Adapted from Iblis-Codex DEBUG_DrawLogicalRooms and AUTOMAP_DrawRoomCollision (1.14d 0x0045B8B0, 0x0045B4F0; the
// latter inlined here). D2R drops the display-type check and passes the player's logical room index on to the room
// tile overlay (0x1400B9CD0).
#include "D2Assert.h"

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

struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};

extern int gnAutomapOriginX_0000000142A26BA8;   // 0x0000000142A26BA8
extern int gnAutomapOriginY_0000000142A26BAC;   // 0x0000000142A26BAC

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402EFA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001402EFA80
void sub_0000000140904B00(int nX, int nY, const char* szFormat, ...);   // 0x0000000140904B00
void sub_00000001402EFB40(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords);   // 0x00000001402EFB40
void DUNGEON_GameSubtileToClientCoords(int* pX, int* pY);   // 0x0000000140334E00
void sub_000000014065BE50(tagRECT* pRect, unsigned char nColor);   // 0x000000014065BE50
void sub_00000001400B9CD0(D2ActiveRoomStrc* pRoom, int nIndex);   // 0x00000001400B9CD0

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

static __forceinline void AUTOMAP_DrawRoomCollision(D2ActiveRoomStrc* pRoom)
{
    D2DrlgCoordsStrc tCoords;
    sub_00000001402EFB40(pRoom, &tCoords);
    for (int nY = tCoords.nSubtileY + 2; nY < tCoords.nSubtileY + tCoords.nSubtileHeight + 5; nY += 5)
    {
        for (int nX = tCoords.nSubtileX + 3; nX < tCoords.nSubtileX + tCoords.nSubtileWidth + 5; nX += 5)
        {
            const int nCollision = sub_00000001402EFA80(pRoom, nX, nY);
            int nScreenX = nX;
            int nScreenY = nY;
            DUNGEON_GameSubtileToClientCoords(&nScreenX, &nScreenY);
            tagRECT tRect;
            tRect.left = nScreenX - gnAutomapOriginX_0000000142A26BA8 - 0x10;
            tRect.right = nScreenX - gnAutomapOriginX_0000000142A26BA8 + 0x10;
            tRect.top = nScreenY - gnAutomapOriginY_0000000142A26BAC;
            tRect.bottom = nScreenY - gnAutomapOriginY_0000000142A26BAC + 0x10;
            sub_000000014065BE50(&tRect, 0x46);
            nScreenX = nScreenX - 7 - gnAutomapOriginX_0000000142A26BA8;
            nScreenY = nScreenY - gnAutomapOriginY_0000000142A26BAC;
            sub_0000000140904B00(nScreenX, nScreenY, "%d", nCollision);
        }
    }
}

// 0x00000001400B90C0
void DEBUG_DrawLogicalRooms()
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    const int nX = UNITS_GetClientX(pPlayer);
    const int nY = UNITS_GetClientY(pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    const int nIndex = sub_00000001402EFA80(pRoom, nX, nY);
    sub_0000000140904B00(10, 0x37, "Logical Room->%d", nIndex);
    AUTOMAP_DrawRoomCollision(pRoom);
    sub_00000001400B9CD0(pRoom, nIndex);
}
