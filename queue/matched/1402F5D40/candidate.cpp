#include "D2Assert.h"
#include <string.h>

struct D2GameStrc;
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x38 - 0x0C];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x160 - 0x40];
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0xA8 - 0x44];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
#pragma pack(push, 1)
struct PacketPickUpItem_1402F5D40
{
    unsigned char nHeader;                  // 0x00
    int nItemId;                            // 0x01
    int nX;                                 // 0x05
    int nY;                                 // 0x09
    int bCursor;                            // 0x0D
};
#pragma pack(pop)

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_00000001402817F0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402817F0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470
bool sub_00000001402D0EA0(D2UnitStrc* pUnit, unsigned int nItemId, bool bArg3, int nArg4, bool bArg5, bool bArg6);   // 0x00000001402D0EA0
// iblis: differs its body returns in al alone (mov al, 1 and xor al, al) and this caller tests al

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
// Looks for an item on the ground in the rooms around a unit.
inline D2UnitStrc* FindItem_1402F5D40(D2UnitStrc* pUnit, int nItemId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2UnitStrc* pItem = nullptr;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        D2_ASSERT(ppRoomList[i]);
        for (D2UnitStrc* pNext = ppRoomList[i]->pUnitFirst; pNext; pNext = pNext->pRoomNext)
        {
            if (pNext->dwUnitType == 4 && pNext->dwUnitId == nItemId)
                pItem = pNext;
        }
    }
    return pItem;
}

// A client's packet to pick an item up from the ground: 0 when it went well, 1 when the item isn't there, 4 when it is
// too far away to reach.
// 0x00000001402F5D40
int sub_00000001402F5D40(D2GameStrc* pGame, D2UnitStrc* pUnit, const PacketPickUpItem_1402F5D40* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(PacketPickUpItem_1402F5D40));
    PacketPickUpItem_1402F5D40 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    D2UnitStrc* pItem = FindItem_1402F5D40(pUnit, tPacket.nItemId);
    if (!pItem || UNITS_GetXPosition(pItem) != tPacket.nX || UNITS_GetYPosition(pItem) != tPacket.nY)
        return 1;
    const unsigned int nDistance = sub_00000001402817F0(pUnit, pItem);
    if (nDistance > 50)
        return 1;
    if (nDistance > 4 || UNITS_TestCollisionBetweenInteractingUnits(pUnit, pItem, 0x804))
        return 4;
    if (sub_00000001402D0EA0(pUnit, tPacket.nItemId, tPacket.bCursor != 0, 4, true, false))
        return 0;
    return 1;
}
