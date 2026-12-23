#include "D2Assert.h"

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
struct Target_14035EB80
{
    int nId;
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
template<class T>
inline void D2GAME_SendPacket(Target_14035EB80* pTarget, const T& tPacket)
{
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}
struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2CoordStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileXPos;                          // 0x10
    int nTileYPos;                          // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x60];
    D2CoordStrc tCoords;                    // 0x80
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x8];
    unsigned short nTargetPosX;             // 0x10
    unsigned short nTargetPosY;             // 0x12
    char unk0x14[0x20];
    int nUnk34;                             // 0x34
    char unk0x38[0x38];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct Coord
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    Target_14035EB80* pClient;              // 0xF0
    char unk0xF8[0x18];
    unsigned char nPositionHistoryIndex;    // 0x110
    char unk0x111[0x7];
    unsigned long long nPositionHistoryTick;   // 0x118
    Coord aPositionHistory[20];             // 0x120
    Coord tTeleport;                        // 0x1C0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0x20];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0xE8];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x4C];
    int cachedType;                         // 0x178
    int cachedKind;                         // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
};
struct Coord_14028D740
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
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
struct Game;
struct Unit;
struct Object_000000014026C740;
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_000000014026AB30(Object_000000014026C740* pObject, int nMode);   // 0x000000014026AB30
void sub_000000014026A880(D2UnitStrc* pUnit);   // 0x000000014026A880
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, Coord* pCoord, Coord* pOut, int nSize, unsigned int nMask, unsigned int nMask2, int nArg7, int nArg8, int nArg9);   // 0x00000001402ACDB0
int sub_000000014028D740(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, Coord_14028D740 tTile);   // 0x000000014028D740
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_0000000140375C40(Game* game, Unit* unit, int nFlags);   // 0x0000000140375C40
int sub_000000014037A570(Game* game, Unit* unit);   // 0x000000014037A570
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int);   // 0x0000000140336310
void sub_00000001403649A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nX, int nY);   // 0x00000001403649A0

inline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
inline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
    return pUnit->width;
}
inline void PATH_SetTile(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY)
{
    const int nOldX = UNITS_GetX(pUnit);
    const int nOldY = UNITS_GetY(pUnit);
    pPath->pTargetUnit = nullptr;
    pPath->nTargetPosX += nX - nOldX;
    pPath->nTargetPosY += nY - nOldY;
}
inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords)
{
    *pCoords = pRoom->tCoords;
}
inline D2CoordStrc DUNGEON_GetCoords(const D2ActiveRoomStrc* pRoom)
{
    return pRoom->tCoords;
}
inline void D2GAME_PACKETS_SendPacket0x07(Target_14035EB80* pClient, unsigned char nLevelId, unsigned short nTileX, unsigned short nTileY)
{
    D2GSPacketSrv07 tPacket;
    tPacket.nHeader = 7;
    tPacket.nTileX = nTileX;
    tPacket.nTileY = nTileY;
    tPacket.nLevelId = nLevelId;
    D2GAME_SendPacket(pClient, tPacket);
}
inline Coord_14028D740 MakeTile(unsigned short nX, unsigned short nY)
{
    Coord_14028D740 t;
    t.nX = nX;
    t.nY = nY;
    return t;
}
inline int PATH_Place(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, unsigned short nX, unsigned short nY)
{
    Coord_14028D740 tTile;
    tTile.nX = nX;
    tTile.nY = nY;
    return sub_000000014028D740(pPath, pRoom, tTile);
}
__forceinline void SUNIT_RefreshRoom(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001402AA2B0(pUnit);
    pUnit->secondaryFlags |= 0x10000;
    sub_0000000140375C40(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 0);
}

// Puts a unit at a place at once, in the room there or the nearest free spot of it; 0 when there is none.
// 0x000000014037A5F0
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int bSkipCollisionSearch, int bKeepTarget)
{
    D2_ASSERT(pUnit);
    D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    D2_ASSERT(pPath);
    unsigned short nTileX;
    unsigned short nTileY;
    {
        Coord tCoord;
        tCoord.x = nX;
        tCoord.y = nY;
        if (!pRoom)
        {
            pRoom = sub_000000014029DA80(nullptr, nX, nY);
            if (!pRoom)
                pRoom = sub_000000014029DA80(pUnitRoom, nX, nY);
            if (!pRoom)
                return 0;
        }
        if (!bSkipCollisionSearch)
        {
            sub_000000014026AB30(reinterpret_cast<Object_000000014026C740*>(pUnit), 1);
            pRoom = FreeCoordinatesImpl(pRoom, &tCoord, nullptr, UNITS_GetUnitSizeX(pUnit), 0x1C09, 0x1C09, 0, 50, 1);
            sub_000000014026A880(pUnit);
            nY = tCoord.y;
            nX = tCoord.x;
        }
        if (!pRoom)
            return 0;
        nTileY = static_cast<unsigned short>(tCoord.y);
        nTileX = static_cast<unsigned short>(tCoord.x);
    }
    if (bKeepTarget)
        PATH_SetTile(pPath, pUnit, nTileX, nTileY);
    Coord_14028D740 tTile;
    tTile.nX = nTileX;
    tTile.nY = nTileY;
    if (!sub_000000014028D740(pPath, pRoom, tTile))
        return 0;
    pPath->nUnk34 = 0;
    if (bKeepTarget)
        pUnit->secondaryFlags |= 0x40000000;
    if (pUnit->dwUnitType == 0)
    {
        Target_14035EB80* pClient = pUnit->pPlayerData->pClient;
        D2CoordStrc tRoomCoords;
        DUNGEON_GetRoomCoordinates(pRoom, &tRoomCoords);
        D2GAME_PACKETS_SendPacket0x07(pClient, static_cast<unsigned char>(DUNGEON_GetLevelIdFromRoom(pRoom)), static_cast<unsigned short>(tRoomCoords.nTileXPos), static_cast<unsigned short>(tRoomCoords.nTileYPos));
        SUNIT_RefreshRoom(pGame, pUnit);
        D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pUnit);
        const unsigned char nIndex = pPlayerData->nPositionHistoryIndex;
        pPlayerData->tTeleport.x = nX;
        pPlayerData->tTeleport.y = nY;
        pPlayerData->nPositionHistoryTick = GetTickCount64();
        pPlayerData->aPositionHistory[nIndex].x = nX;
        pPlayerData->aPositionHistory[nIndex].y = nY;
        ++pPlayerData->nPositionHistoryIndex;
        if (pPlayerData->nPositionHistoryIndex >= 20)
            pPlayerData->nPositionHistoryIndex = 0;
        sub_0000000140336310(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 14, pGame->dwGameFrame + 50, sub_000000014037A570, 0, 0, 0);
        sub_00000001403649A0(pGame, pUnit, nX, nY);
    }
    else
    {
        SUNIT_RefreshRoom(pGame, pUnit);
    }
    return 1;
}
