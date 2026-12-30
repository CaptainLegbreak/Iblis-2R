#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x160 - 0x04];
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2RoomCoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x80 - 0x44];
    D2RoomCoordStrc tCoords;                // 0x80
    char unk0xA0[0xA8 - 0xA0];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int DRLG_GetDistanceToXY(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140281A90
// iblis: differs the same object, seen through the types this unit names
int sub_000000014038FE00(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x000000014038FE00

__forceinline D2UnitStrc* DUNGEON_GetFirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pUnitFirst;
}
__forceinline D2UnitStrc* UNITS_GetNextInRoom(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}
__forceinline void DUNGEON_GetRoomCoords(D2ActiveRoomStrc* pRoom, D2RoomCoordStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords)); 
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
__forceinline bool DUNGEON_IsRoomInReach(D2ActiveRoomStrc* pRoom, int nX, int nY, int nReach)
{
    D2RoomCoordStrc tCoords;
    DUNGEON_GetRoomCoords(pRoom, &tCoords);
    if (nX + nReach >= tCoords.nX)
    {
        if (nY + nReach >= tCoords.nY || nY - nReach <= tCoords.nY + tCoords.nHeight)
            return true;
        return false;
    }
    if (nX - nReach > tCoords.nX + tCoords.nWidth)
        return false;
    if (nY + nReach >= tCoords.nY || nY - nReach <= tCoords.nY + tCoords.nHeight)
        return true;
    return false;
}

// The unit nearest to a point, in the rooms around another unit, that 0x14038FE00 accepts for that unit.
// 0x0000000140295D60
D2UnitStrc* sub_0000000140295D60(unsigned char nVersion, D2UnitStrc* pUnit, int nX, int nY, int nRadius)
{
    // non-original: every caller passes 0 for the radius, and the link knew it (it also put in the only callback, 0x14038FE00).
    nRadius = 0;
    if (nRadius == 0)
        nRadius = 0x10000;
    const int nReach = nRadius;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
    D2UnitStrc* pNearest = nullptr;
    int nNearest = 0xFFFF;
    for (int i = 0; i < (int)nRooms; ++i)
    {
        if (!DUNGEON_IsRoomInReach(ppRooms[i], nX, nY, nReach))
            continue;
        for (D2UnitStrc* p = DUNGEON_GetFirstUnit(ppRooms[i]); p; p = UNITS_GetNextInRoom(p))
        {
            const int nDistance = DRLG_GetDistanceToXY(p, nX, nY);
            if (nDistance < nReach && nDistance < nNearest && sub_000000014038FE00(nVersion, p, pUnit))
            {
                pNearest = p;
                nNearest = nDistance;
            }
        }
    }
    return pNearest;
}
