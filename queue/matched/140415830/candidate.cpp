// 0x0000000140415830
#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nVersion;                 // 0x106
};

struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x008[0x38 - 0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char unk0x040[0x128 - 0x40];
    unsigned int secondaryFlags;            // 0x128
};

struct D2RoomStrc_1402E72C0;
struct D2LogicalSubsetStrc;

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomStrc_1402E72C0* data;             // 0x18
};

struct D2PathPointStrc { unsigned short X, Y; };

struct Tables { char pad00[0xF98]; int monsterCount; };
struct D2DataTablesSlotStrc { Tables* tables; void* unused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
int sub_00000001402ABEC0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
D2LogicalSubsetStrc* sub_00000001402E72C0(D2RoomStrc_1402E72C0* pRoom, int nTileX, int nTileY);   // 0x00000001402E72C0
int sub_000000014035FAB0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pSubset, int nMonsterId, int* pX, int* pY, int a7);   // 0x000000014035FAB0
int Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x000000014037A5F0
// iblis: differs this caller tests the result (test eax,eax after the call), so it returns int
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) { return hPath->wPosX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) { for (int nOnce = 1; nOnce; --nOnce) {} return hPath->wPosY; }   // non-original: the empty loop leaves no code but keeps the original's register choice

inline int UNITS_GetUnitYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetUnitXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, short nMonsterId)
{
    if (nMonsterId >= 0)
    {
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (nMonsterId < g_aDataTables[nVersion].tables->monsterCount)
            return nMonsterId;
    }
    return -1;
}

// Puts pTarget next to pUnit: a free spawn spot in pUnit's room subset first, pUnit's own position after.
// 0x0000000140415830
int sub_0000000140415830(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
    D2ActiveRoomStrc*& pRoom = pUnitRoom;   // non-original: the alias keeps the original's block order
    if (!pRoom)
        return 0;

    const int nY = UNITS_GetUnitYPosition(pUnit);
    const int nX = UNITS_GetUnitXPosition(pUnit);
    D2RoomStrc_1402E72C0* pRoomEx = pRoom->data;
    D2LogicalSubsetStrc* pSubset = sub_00000001402E72C0(pRoomEx, nX / 5, nY / 5);
    const int nMonsterId = MONSTERS_ValidateMonsterId(pGame->nVersion, !pTarget ? -1 : pTarget->dwClassId);
    {
        int nSpawnX;
        int nSpawnY;
        if (sub_000000014035FAB0(pGame, pRoom, pSubset, nMonsterId, &nSpawnX, &nSpawnY, 0))
        {
            const int nPosY = nSpawnY;
            const int nPosX = nSpawnX;
            pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nPosX, nPosY);
            if (pRoom && Teleport(pGame, pTarget, pRoom, nPosX, nPosY, 0, 0))
                goto placed;
        }
    }

    {
        const D2PathPointStrc tCoords = sub_000000014027E790(pUnit);
        pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, tCoords.X, tCoords.Y);
        if (!pRoom)
            return 0;

        bool bPlaced = Teleport(pGame, pTarget, pRoom, tCoords.X, tCoords.Y, 0, 0) != 0;
        if (!bPlaced && !sub_00000001402ABEC0(pRoom, tCoords.X, tCoords.Y, PATH_GetUnitCollisionPattern(pTarget), 0xC01))
            bPlaced = Teleport(pGame, pTarget, pRoom, tCoords.X, tCoords.Y, 1, 0) != 0;
        if (!bPlaced)
            return 0;
    }

placed:
    sub_00000001402AA2B0(pTarget);
    if (pTarget)
        pTarget->secondaryFlags |= 0x10000;
    sub_000000014042C5B0(pGame, pTarget, 5);
    return 1;
}
