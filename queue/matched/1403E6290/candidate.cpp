#include "D2Assert.h"
#include <cstring>

struct D2GameStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2ActiveRoomStrc;

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
    char _unk0x20[0x80 - 0x20];
    D2DrlgCoordsStrc tCoords;               // 0x80
};

struct Target_14035EB80
{
    int nId;                                // 0x00
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    Target_14035EB80* pClient;              // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0xD8 - 0x40];
    D2GameStrc* pUnkD8;                      // 0xD8
    char _unk0xE0[0x128 - 0xE0];
    unsigned int secondaryFlags;                  // 0x128
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pData);
};

#pragma pack(push, 1)
struct D2GSPacketSrv07
{
    unsigned char nHeader;                  // 0x00
    unsigned short nTileX;                  // 0x01
    unsigned short nTileY;                  // 0x03
    unsigned char nLevelId;                 // 0x05
};
#pragma pack(pop)

extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pSpawnPoint, D2CoordStrc* pFieldCoord, int nUnitSize, unsigned int nMask, unsigned int nFieldMask, int bAllowNeighborRooms, int nMaxDistance, int nPosIncrementValue);   // 0x00000001402ACDB0
// iblis: differs the same object, seen through the types this unit names
int Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        *pCoord = pUnit->pStaticPath->tGameCoords;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = PATH_GetXPosition(pUnit->pDynamicPath);
            pCoord->nY = PATH_GetYPosition(pUnit->pDynamicPath);
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

inline D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(D2DrlgCoordsStrc));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(D2DrlgCoordsStrc));
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
    {
        // non-original: a loop that does nothing; it keeps the two coordinates from being read as one
        for (int nOnce = 1; nOnce; --nOnce)
        {
        }
        return 0;
    }
    return pRoom->data->pLevel->nLevelId;
}

inline Target_14035EB80* UnitGetClient(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != UNIT_PLAYER)
    {
        return nullptr;
    }
    return pPlayer->pPlayerData->pClient;
}

inline void D2GAME_PACKETS_SendPacket(Target_14035EB80* pTarget, const void* pPacket, unsigned long long nSize)
{
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035EB80 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
    }
}

inline void D2GAME_PACKETS_SendPacket0x07(Target_14035EB80* pTarget, int nLevelId, const D2DrlgCoordsStrc& tCoords)
{
    D2GSPacketSrv07 tPacket;
    tPacket.nHeader = 7;
    tPacket.nTileX = tCoords.nTileX;
    tPacket.nTileY = tCoords.nTileY;
    tPacket.nLevelId = nLevelId;
    D2GAME_PACKETS_SendPacket(pTarget, &tPacket, sizeof(tPacket));
}

inline bool OBJMODE_MoveToUnit(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
    D2CoordStrc tCoord;
    UNITS_GetCoords(pUnit, &tCoord);
    return FreeCoordinatesImpl(pRoom, &tCoord, nullptr, 3, 0x1C09, 0x1C09, 0, 50, 1) && Teleport(SUNIT_GetGameFromUnit(pPlayer), pPlayer, pRoom, tCoord.nX, tCoord.nY, 0, 0);
}

// Moves a player next to a unit in pRoom and tells the player's client about the room.
// After Iblis-Codex's OBJMODE_TeleportToUnit.
// 0x00000001403E6290
void OBJMODE_TeleportToUnit(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom)
{
    if (OBJMODE_MoveToUnit(pPlayer, pUnit, pRoom))
    {
        D2DrlgCoordsStrc tRoomCoords;
        DUNGEON_GetRoomCoordinates(pRoom, &tRoomCoords);
        D2GAME_PACKETS_SendPacket0x07(UnitGetClient(pPlayer), DUNGEON_GetLevelIdFromRoom(pRoom), tRoomCoords);
        sub_00000001402AA2B0(pPlayer);
        if (pPlayer)
        {
            pPlayer->secondaryFlags |= 0x10000;
        }
    }
}
