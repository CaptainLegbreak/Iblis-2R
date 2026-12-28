#include "D2Assert.h"

// After Iblis-Codex's LEVEL_ChangeAct (1.14d 0x0053ACC0, Source/D2Game/GAME/Level.cpp).

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
    char unk0x107[0x190 - 0x107];
    D2DrlgActStrc** actII;                  // 0x190
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int nState;                             // 0x004
    char unk0x008[0x26C - 0x08];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    D2UnitStrc* pPlayer;                    // 0x278
    char unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    unsigned char nActNo;                     // 0x2B8
    char unk0x2B9[0x2C0 - 0x2B9];
    D2ActiveRoomStrc* pRoom;                // 0x2C0
    char unk0x2C8[0x4E0 - 0x2C8];
    unsigned int dwFlags;                   // 0x4E0
};
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x34 - 0x08];
    int nUnk34;                        // 0x34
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
    char unk0x008[0x18 - 0x08];
    unsigned char nAct;                     // 0x018
    D2DrlgActStrc* pDrlgAct;                // 0x020
    char unk0x028[0x38 - 0x28];
    union
    {
        D2DynamicPathStrc* pPath;           // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x040[0x128 - 0x40];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x178 - 0x12C];
    int cachedType;                        // 0x178
    int cachedKind;                     // 0x17C
    int width;                       // 0x180
    int height;                       // 0x184
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Coord_140246710
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Target_140313930;
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, StringRange_140313930* pData);
};

unsigned char DATATBLS_GetActFromLevel(unsigned char nVersion, int nLevel);   // 0x0000000140212520
void sub_00000001402ED5D0(D2GameStrc* pGame, unsigned char nAct);   // 0x00000001402ED5D0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void PLAYERPETS_RemoveAll(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403179E0
int sub_000000014024E370(D2UnitStrc* pUnit);   // 0x000000014024E370
int sub_0000000140237600(D2UnitStrc* pUnit);   // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc* pUnit);   // 0x00000001402376B0
// noalias (non-original): the link knew that neither keeps the addresses it gets
__declspec(noalias) D2ActiveRoomStrc* sub_00000001401F75B0(unsigned char nVersion, D2DrlgActStrc* pAct, int nLevel, int nTileCalc, int* pX, int* pY, int nSize);   // 0x00000001401F75B0
// iblis: differs the same function, seen through the types this unit names
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pField, int nSize, unsigned int nMask, unsigned int nFieldMask, int nArg7, int nMaxDistance, int nArg9);   // 0x0000000140265040
// iblis: differs the same function, seen through the types this unit names
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_0000000140246710(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, Coord_140246710 tTile);   // 0x0000000140246710
void sub_000000014032A7F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x000000014032A7F0
void CLIENTS_ChangeRoom(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom);   // 0x00000001402E9950
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001402E9F00(D2ClientStrc* pClient, unsigned char nAct);   // 0x00000001402E9F00
// iblis: differs the same function, seen through the types this unit names
void sub_00000001402ED3E0(D2GameStrc* pGame, D2ClientStrc* pClient);   // 0x00000001402ED3E0
// iblis: differs the same function, seen through the types this unit names
void sub_00000001402ED500(D2DrlgActStrc* pAct, D2ClientStrc* pClient);   // 0x00000001402ED500
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void PLAYERPETS_UpdatePetsForOwnerMove(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140319620

__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pUnit = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pUnit)
        pClient->pPlayer = nullptr;
    return pUnit;
}
__forceinline int UNITS_GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->width = sub_0000000140237600(pUnit);
        pUnit->height = sub_00000001402376B0(pUnit);
    }
    return pUnit->width;
}
__forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
__forceinline int PATH_PlaceUnitAtDestination(D2DynamicPathStrc* pPath, D2ActiveRoomStrc* pRoom, unsigned short nX, unsigned short nY)
{
    Coord_140246710 tTile;
    tTile.nX = nX;
    tTile.nY = nY;
    if (!sub_0000000140246710(pPath, pRoom, tTile))
        return 0;
    pPath->nUnk34 = 0;
    return 1;
}
__forceinline void CLIENTS_SetRoomInClient(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom)
{
    if (pRoom != pClient->pRoom)
        CLIENTS_ChangeRoom(pClient, pRoom);
    pClient->pRoom = pRoom;
}
__forceinline void D2GAME_PACKETS_SendHeaderOnlyPacket(D2ClientStrc* pClient, unsigned char nHeader)
{
    unsigned char tPacket = nHeader;
    sub_00000001403147B0((Target_140313930*)pClient);
    StringRange_140313930 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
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
__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    return pUnit->pPath ? pUnit->pPath->nXPos : 0;
}

// Takes a player to a level of another act: loads the act, finds a free place at its entry, and moves the player, the
// client and the pets there.
// 0x00000001402ED740
void LEVEL_ChangeAct(D2GameStrc* pGame, D2ClientStrc* ptClient, int nDestinationLevelId, int nTileCalc)
{
    D2_ASSERT(ptClient);
    const unsigned char nNewAct = DATATBLS_GetActFromLevel(pGame->nItemFormat, nDestinationLevelId);
    D2_ASSERT(nNewAct != ptClient->nActNo);
    if (!pGame->actII[nNewAct])
        sub_00000001402ED5D0(pGame, nNewAct);
    ptClient->nState = 5;
    D2UnitStrc* hUnit = CLIENTS_GetPlayerFromClient(ptClient);
    D2_ASSERT(hUnit);
    if (pGame->nItemFormat == 1 && hUnit->dwUnitType == 0)
        PLAYERPETS_RemoveAll(pGame, hUnit);
    sub_000000014024E370(hUnit);

    int nX;
    int nY;
    const int nSize = UNITS_GetUnitSizeX(hUnit);
    D2DrlgActStrc* pAct = pGame->actII[nNewAct];
    const unsigned char nFormat = pGame->nItemFormat;
    D2ActiveRoomStrc* pSpawnRoom = sub_00000001401F75B0(nFormat, pAct, nDestinationLevelId, nTileCalc, &nX, &nY, nSize);
    if (!pSpawnRoom)
        return;
    D2CoordStrc tSpawnPoint;
    tSpawnPoint.nX = nX;
    tSpawnPoint.nY = nY;
    D2ActiveRoomStrc* pRoom = COLLISION_GetFreeCoordinatesImpl(pSpawnRoom, &tSpawnPoint, nullptr, UNITS_GetUnitSizeX(hUnit), 0x1C89, 0x1C89, 0, 50, 5);
    if (!pRoom)
        return;

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(hUnit);
    D2ActiveRoomStrc* pOldRoom = UNITS_GetRoom(hUnit);
    D2_ASSERT(PATH_PlaceUnitAtDestination(pPath, nullptr, 0, 0));
    sub_000000014032A7F0(pGame, hUnit, pOldRoom);
    D2_ASSERT(PATH_PlaceUnitAtDestination(pPath, pRoom, tSpawnPoint.nX, tSpawnPoint.nY));

    CLIENTS_SetRoomInClient(ptClient, nullptr);
    D2GAME_PACKETS_SendHeaderOnlyPacket(ptClient, 5);
    sub_00000001402E9F00(ptClient, nNewAct);
    hUnit->pDrlgAct = pGame->actII[nNewAct];
    hUnit->nAct = nNewAct;
    sub_00000001402ED3E0(pGame, ptClient);
    sub_00000001402ED500(pGame->actII[nNewAct], ptClient);
    CLIENTS_SetRoomInClient(ptClient, pRoom);
    sub_0000000140262540(hUnit);
    hUnit->secondaryFlags |= 0x10000;
    sub_000000014032A7F0(pGame, hUnit, nullptr);
    sub_0000000140262540(hUnit);
    if ((unsigned int)hUnit->dwUnitType <= 0)   // a player (written so that the compiler keeps the type test in the getter below)
        PLAYERPETS_UpdatePetsForOwnerMove(pGame, hUnit, CLIENTS_GetUnitX(hUnit), UNITS_GetYPosition(hUnit));
}
