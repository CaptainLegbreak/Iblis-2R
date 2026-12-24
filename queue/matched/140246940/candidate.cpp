#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

struct Coord_140246940
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Point_140246940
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
    Coord_140246940 tFirstPoint;            // 0x204
};

void sub_0000000140264910(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x0000000140264910
void sub_0000000140264680(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, unsigned int nMask);   // 0x0000000140264680
void COLLISION_SetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x0000000140264740
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nCollisionMask);   // 0x00000001402649E0
void sub_0000000140244BB0(D2DynamicPathStrc* pPath, Point_140246940 tPosition, D2ActiveRoomStrc* pRoom);   // 0x0000000140244BB0
// iblis: differs the verified units that call it name the path, the point and the room their own way; the layout is the same
void sub_0000000140245B60(D2DynamicPathStrc* pPath);   // 0x0000000140245B60
// iblis: differs the verified units that call it name the path, the point and the room their own way; the layout is the same
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60

// Takes a mask off one place and puts it on another.
__forceinline void COLLISION_TeleportUnitCollisionMask(D2ActiveRoomStrc* pOldRoom, int nOldX, int nOldY, D2ActiveRoomStrc* pNewRoom, int nNewX, int nNewY, int nPattern, int nMask)
{
    if (!pOldRoom)
        return;
    COLLISION_ResetMaskWithPattern(pOldRoom, nOldX, nOldY, nPattern, nMask);
    COLLISION_SetMaskWithPattern(pNewRoom, nNewX, nNewY, nPattern, nMask);
}
// The same for a missile.
__forceinline void MoveMissileMask(D2ActiveRoomStrc* pOldRoom, int nOldX, int nOldY, D2ActiveRoomStrc* pNewRoom, int nNewX, int nNewY, int nPattern, int nMask)
{
    if (pOldRoom)
        sub_0000000140264910(pOldRoom, nOldX, nOldY, nPattern, nMask);
    sub_0000000140264680(pNewRoom, nNewX, nNewY, nPattern, nMask);
}

// Moves a dynamic path to a place in a room as 0x140246710 does, without noting what a missile hits there.
// 0x0000000140246940
int sub_0000000140246940(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, Coord_140246940 tTile)
{
    D2UnitStrc* pUnit = pPath->pUnit;
    const unsigned short nOldX = pPath->nTileX;
    const unsigned short nOldY = pPath->nTileY;
    if (pUnit && pUnit->dwUnitType == 3)
    {
        if (tTile.nX == 0 && tTile.nY == 0)
            sub_0000000140264910(pPath->pRoom, nOldX, nOldY, pPath->nMissilePattern, pPath->nFootprintMask);
        else
            MoveMissileMask(pPath->pRoom, nOldX, nOldY, pRoom, tTile.nX, tTile.nY, pPath->nMissilePattern, pPath->nFootprintMask);
    }
    else
    {
        if (tTile.nX == 0 && tTile.nY == 0)
            COLLISION_ResetMaskWithPattern(pPath->pRoom, nOldX, nOldY, pPath->nMode, pPath->nFootprintMask);
        else
            COLLISION_TeleportUnitCollisionMask(pPath->pRoom, nOldX, nOldY, pRoom, tTile.nX, tTile.nY, pPath->nMode, pPath->nFootprintMask);
    }
    if (pPath->pRoom != pRoom)
        pPath->dwFlags |= 1;

    Point_140246940 tPosition;
    tPosition.nX = (tTile.nX << 16) + 0x8000;
    tPosition.nY = (tTile.nY << 16) + 0x8000;
    sub_0000000140244BB0(pPath, tPosition, pRoom);
    if (tTile.nX != 0 || tTile.nY != 0)
        D2_ASSERT(COLLISION_GetRoomBySubTileCoordinates(pRoom, tTile.nX, tTile.nY));
    sub_0000000140245B60(pPath);
    return 1;
}
