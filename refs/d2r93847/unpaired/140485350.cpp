// iblis: std:c++17
// 0x0000000140485350  Source/D2Game/Game/Clients.cpp
// Adapted from Iblis-Codex CLIENTS_SpawnPlayer (1.14d, Source/D2Game/GAME/Clients.cpp) and D2MOO (MIT): puts a joining
// player into the game (at the act's town start when no room is given), tells the client, and restores the player's
// corpses: mercenary corpses are revived as hirelings, player corpses are placed at the town start.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2InventoryStrc;
struct D2CorpseStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;

bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*); // 0x0000000140075BF0

struct D2ActVector
{
    D2DrlgActStrc** pData;
    Size nSize;
    Size nCapacity;

    D2DrlgActStrc*& operator[](Size n);   // 0x0000000140482B90

    __forceinline D2DrlgActStrc*& get(Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x89];
    D2ActVector tActs;                               // +0x190
    char _unk0x1A8[0x20];
    int dwMonSeed;                                   // +0x1C8
};

struct D2ClientStrc
{
    char _unk0x000[0x2B8];
    unsigned char nActNo;                            // +0x2B8
    char _unk0x2B9[0x7];
    D2ActiveRoomStrc* hRoom;                         // +0x2C0
    char _unk0x2C8[0x218];
    unsigned int dwFlags;                            // +0x4E0
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;                                   // +0x00
    int nSubtileY;                                   // +0x04
    int nSubtileWidth;                               // +0x08
    int nSubtileHeight;                              // +0x0C
    int nTileXPos;                                   // +0x10
    int nTileYPos;                                   // +0x14
    char _unk0x18[0x8];                              // D2R: 0x20 bytes on the stack here
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

int sub_00000001402EF980(D2DrlgActStrc* pAct);   // 0x00000001402EF980
int sub_000000014034B580(D2UnitStrc* pUnit);   // 0x000000014034B580
D2ActiveRoomStrc* DUNGEON_FindActSpawnLocationEx(unsigned char nDataSet, D2DrlgActStrc* pAct, int nLevelId, int nTileIndex, int* pX, int* pY, int nUnitSize);   // 0x00000001402EF8B0
// iblis: differs this caller passes the data set byte as the first argument (movzx ecx, byte [pGame+0x106])
void sub_00000001402EFB40(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords);   // 0x00000001402EFB40
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void sub_000000014047D2D0(D2ClientStrc* pClient, int nLevelId, unsigned short nX, unsigned short nY);   // 0x000000014047D2D0
void sub_00000001404871A0(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom);   // 0x00000001404871A0
void sub_000000014048EE10(D2UnitStrc* pUnit, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nUnused);   // 0x000000014048EE10
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_0000000140481140(D2ClientStrc* pClient, unsigned char nHeader, unsigned char nUnitType, int nUnitGUID, unsigned short nX, unsigned short nY, int nArg7, int nArg8);   // 0x0000000140481140
void sub_000000014047E120(D2ClientStrc* pClient, int nMonSeed);   // 0x000000014047E120
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2CorpseStrc* sub_0000000140388780(D2InventoryStrc* pInventory);   // 0x0000000140388780
unsigned int INVENTORY_GetUnitGUIDFromCorpse(D2CorpseStrc* pCorpse);   // 0x000000014038A8D0
int sub_000000014038A900(D2CorpseStrc* pCorpse);   // 0x000000014038A900
// iblis: differs the same body (first dword of the record, null-checked) is called here on a corpse
unsigned int INVENTORY_GetCorpseMercNameId(D2CorpseStrc* pCorpse);   // 0x000000014038A870
D2CorpseStrc* INVENTORY_GetNextCorpse(D2CorpseStrc* pCorpse);   // 0x000000014038A8A0
void sub_0000000140389730(D2InventoryStrc* pInventory, int nUnitId, int bFreeUnit);   // 0x0000000140389730
void sub_000000014053BD30(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned short wName, int nUnitGUID, unsigned short nClassId, int nArg6, int nArg7);   // 0x000000014053BD30
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int DUNGEON_GetTownLevelIdFromActNo(unsigned char nDataSet, unsigned char nAct);   // 0x00000001402EF990
void PLAYER_PlaceCorpse(D2GameStrc* pGame, D2ActiveRoomStrc* hRoom, int nPlayerGUID, D2CoordStrc* pCoord);   // 0x00000001404245C0
void sub_000000014053BC60(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014053BC60

inline void CLIENTS_SetRoomInClient(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom)
{
    if (pRoom != pClient->hRoom)
    {
        sub_00000001404871A0(pClient, pRoom);
    }
    pClient->hRoom = pRoom;
}

// 0x0000000140485350
void CLIENTS_SpawnPlayer(D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2GameStrc* pGame, D2ActiveRoomStrc* hRoom, int nXArg, int nYArg)
{
#line 442 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pGame);
#line 443 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);
#line 444 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pPlayer);
    if (!pGame || !pPlayer || !pClient)
    {
        return;
    }

    const unsigned char nAct = pClient->nActNo;
    int nX;
    int nY;
    if (!hRoom)
    {
        const int nTownLevelId = sub_00000001402EF980(pGame->tActs[nAct]);
        const int nUnitSize = sub_000000014034B580(pPlayer);
        hRoom = DUNGEON_FindActSpawnLocationEx(pGame->nDataSet, pGame->tActs[nAct], nTownLevelId, 0, &nX, &nY, nUnitSize);
#line 462 "D2Game\\src\\Game\\Clients.cpp"
        D2_ASSERT(hRoom);

        D2DrlgCoordsStrc tDrlgCoords;
        sub_00000001402EFB40(hRoom, &tDrlgCoords);
        sub_000000014047D2D0(pClient, DUNGEON_GetLevelIdFromRoom(hRoom), tDrlgCoords.nTileXPos, tDrlgCoords.nTileYPos);
    }
    else
    {
        nX = nXArg;
        nY = nYArg;
    }

    CLIENTS_SetRoomInClient(pClient, hRoom);
    sub_000000014048EE10(pPlayer, nX, nY, pGame, hRoom, 0);
    pClient->dwFlags &= ~1;
#line 481 "D2Game\\src\\Game\\Clients.cpp"
    const int nUnitGUID = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
    const int nUnitType = UNITS_GetUnitType(pPlayer);
    sub_0000000140481140(pClient, 0x15, nUnitType, nUnitGUID, nX, nY, 1, 0);
    sub_000000014047E120(pClient, pGame->dwMonSeed);

#line 488 "D2Game\\src\\Game\\Clients.cpp"
    D2CorpseStrc* pCorpse = sub_0000000140388780(UNITS_GetInventory(pPlayer, __FILE__, __LINE__));
    while (pCorpse)
    {
        const int nCorpseGUID = INVENTORY_GetUnitGUIDFromCorpse(pCorpse);
        if (!sub_000000014038A900(pCorpse))
        {
            const unsigned short wName = INVENTORY_GetCorpseMercNameId(pCorpse);
            pCorpse = INVENTORY_GetNextCorpse(pCorpse);
#line 500 "D2Game\\src\\Game\\Clients.cpp"
            sub_0000000140389730(UNITS_GetInventory(pPlayer, __FILE__, __LINE__), nCorpseGUID, 0);
            if (nCorpseGUID && wName)
            {
                sub_000000014053BD30(pGame, pPlayer, wName, nCorpseGUID, 0xFFFF, 0, 0);
            }
        }
        else
        {
            D2UnitStrc* pCorpsePlayer = SUNIT_GetServerUnit(pGame, 0, nCorpseGUID);
            if (pCorpsePlayer)
            {
                const int nTownLevelId = DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, nAct);
                int nCorpseX = 0;
                int nCorpseY = 0;
                D2ActiveRoomStrc* pSpawnRoom = DUNGEON_FindActSpawnLocationEx(pGame->nDataSet, pGame->tActs.get(nAct), nTownLevelId, 0, &nCorpseX, &nCorpseY, sub_000000014034B580(pCorpsePlayer));
                D2CoordStrc tCoord;
                tCoord.nX = nCorpseX;
                tCoord.nY = nCorpseY;
                PLAYER_PlaceCorpse(pGame, pSpawnRoom, nCorpseGUID, &tCoord);
            }

            pCorpse = INVENTORY_GetNextCorpse(pCorpse);
        }
    }

    sub_000000014053BC60(pGame, pPlayer);
}
