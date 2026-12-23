#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

struct Coord_14028D740
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Point_14028D740
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nTileX;                  // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nTileY;                  // 0x06
    char unk0x08[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char unk0x28[0x18];
    D2UnitStrc* pUnit;                      // 0x40
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[0x0C];
    int nMissilePattern;                    // 0x58
    int nMode;                              // 0x5C
    int nFootprintMask;                     // 0x60
    int nVelocity;                          // 0x64
    unsigned short nCollided;               // 0x68
    char unk0x6A[0x196];
    int nPoints;                            // 0x200
    Coord_14028D740 tFirstPoint;            // 0x204
};

void sub_00000001402AC680(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC680
unsigned short sub_00000001402AC370(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC370
void sub_00000001402AC3F0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, unsigned int nMask);   // 0x00000001402AC3F0
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC4B0
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402AC750
void sub_000000014028BBE0(D2DynamicPathStrc* pPath, Point_14028D740 tPosition, D2ActiveRoomStrc* pRoom);   // 0x000000014028BBE0
// iblis: differs the verified units that call it name the path, the point and the room their own way; the layout is the same
void sub_000000014028CB90(D2DynamicPathStrc* pPath);   // 0x000000014028CB90
// iblis: differs the verified units that call it name the path, the point and the room their own way; the layout is the same
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80

// Takes a mask off one place and puts it on another.
__forceinline void COLLISION_TeleportUnitCollisionMask(D2ActiveRoomStrc* pOldRoom, int nOldX, int nOldY, D2ActiveRoomStrc* pNewRoom, int nNewX, int nNewY, int nPattern, int nMask)
{
    if (!pOldRoom)
        return;
    COLLISION_ResetMaskWithPattern(pOldRoom, nOldX, nOldY, nPattern, nMask);
    COLLISION_SetMaskWithPattern(pNewRoom, nNewX, nNewY, nPattern, nMask);
}
// The same for a missile; returns what the new place already held of the test mask.
__forceinline unsigned short MoveMissileMask(D2ActiveRoomStrc* pOldRoom, int nOldX, int nOldY, D2ActiveRoomStrc* pNewRoom, int nNewX, int nNewY, int nPattern, int nMask, int nTestMask)
{
    if (pOldRoom)
        sub_00000001402AC680(pOldRoom, nOldX, nOldY, nPattern, nMask);
    const unsigned short nCollided = sub_00000001402AC370(pNewRoom, nNewX, nNewY, nPattern, nTestMask);
    sub_00000001402AC3F0(pNewRoom, nNewX, nNewY, nPattern, nMask);
    return nCollided;
}

// Moves a dynamic path to a place in a room: takes the unit's collision mask off the old place, puts it on the new one
// (a missile notes what it hit there) and sets the position to the middle of the tile. Tile 0, 0 only leaves the old place.
// 0x000000014028D740
int sub_000000014028D740(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, Coord_14028D740 tTile)
{
    D2DynamicPathStrc* pThis = pPath;
    D2DynamicPathStrc*& pSelf = pThis;
    if (pSelf->pUnit && pSelf->pUnit->dwUnitType == 3)
    {
        if (tTile.nX == 0 && tTile.nY == 0)
        {
            sub_00000001402AC680(pSelf->pRoom, pSelf->nTileX, pSelf->nTileY, pSelf->nMissilePattern, pSelf->nFootprintMask);
            pSelf->nCollided = 0;
        }
        else
        {
            const unsigned short nOldX = pSelf->nTileX;
            const unsigned short nOldY = pSelf->nTileY;
            if (nOldX == tTile.nX && nOldY == tTile.nY)
                pSelf->dwFlags &= ~8u;
            else
                pSelf->dwFlags |= 8;
            pSelf->nCollided = MoveMissileMask(pSelf->pRoom, nOldX, nOldY, pRoom, tTile.nX, tTile.nY, pSelf->nMissilePattern, pSelf->nFootprintMask, pSelf->nVelocity);
            pSelf->nPoints = 1;
            pSelf->tFirstPoint = tTile;
        }
    }
    else
    {
        const unsigned short nOldX = pSelf->nTileX;
        const unsigned short nOldY = pSelf->nTileY;
        if (tTile.nX == 0 && tTile.nY == 0)
            COLLISION_ResetMaskWithPattern(pSelf->pRoom, nOldX, nOldY, pSelf->nMode, pSelf->nFootprintMask);
        else
            COLLISION_TeleportUnitCollisionMask(pSelf->pRoom, nOldX, nOldY, pRoom, tTile.nX, tTile.nY, pSelf->nMode, pSelf->nFootprintMask);
    }
    if (pSelf->pRoom != pRoom)
        pSelf->dwFlags |= 1;

    Point_14028D740 tPosition;
    tPosition.nX = (tTile.nX << 16) + 0x8000;
    tPosition.nY = (tTile.nY << 16) + 0x8000;
    sub_000000014028BBE0(pSelf, tPosition, pRoom);
    if (tTile.nX != 0 || tTile.nY != 0)
        D2_ASSERT(COLLISION_GetRoomBySubTileCoordinates(pRoom, tTile.nX, tTile.nY));
    sub_000000014028CB90(pSelf);
    return 1;
}
