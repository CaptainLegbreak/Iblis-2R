// Iblis-Codex: QUESTS_SpawnCriticalMonster (Source/D2Game/Quests/QUESTS.CPP).
#include <cstring>

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aPad004[0x120];
    unsigned int dwFlags;                   // 0x124
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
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
    char aPad00[0x80];
    D2DrlgCoordsStrc tCoords;               // 0x80
};
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    unsigned short n32;                     // 0x32
    unsigned int n34;                       // 0x34
    void* p38;                              // 0x38
};

void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom);   // 0x000000014036AF70
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void* sub_000000014042FF30(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30

__forceinline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
__forceinline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nMode, int nSize, unsigned short nFlags)
{
    SpawnArgs_140430680 tArgs;
    tArgs.pGame = pGame;
    tArgs.pRoom = pRoom;
    tArgs.p10 = nullptr;
    tArgs.n18 = nMonsterId;
    tArgs.n1C = nMode;
    tArgs.n20 = 0;
    tArgs.nX = nX;
    tArgs.nY = nY;
    tArgs.n2C = nSize;
    tArgs.n30 = nFlags;
    tArgs.p38 = nullptr;
    return static_cast<D2UnitStrc*>(sub_000000014042FF30(&tArgs));
}

// Spawns a monster a quest can't do without, at the place asked for or as near to it as it will go.
// 0x000000014036BC40
D2UnitStrc* sub_000000014036BC40(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuestFlags, short nMonsterId)
{
    D2ActiveRoomStrc* pFreeRoom = pRoom;
    D2DrlgCoordsStrc tRoomCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tRoomCoords);
    D2CoordStrc tCoord;
    tCoord.nX = nX;
    tCoord.nY = nY;
    int nCounter = 0;
    while (tCoord.nX < tRoomCoords.nSubtileX || tCoord.nY < tRoomCoords.nSubtileY || tCoord.nX >= tRoomCoords.nSubtileX + tRoomCoords.nSubtileWidth - 1
        || tCoord.nY >= tRoomCoords.nSubtileY + tRoomCoords.nSubtileHeight - 1)
    {
        ++nCounter;
        ++tCoord.nX;
        ++tCoord.nY;
        if (nCounter > 20)
        {
            tCoord.nX = nY;
            break;
        }
    }

    sub_000000014036AF70(pGame, pRoom, &tCoord, 2, 0x100, &pFreeRoom);
    D2ActiveRoomStrc* pSpawnRoom = pFreeRoom;
    int nSpawnX;
    int nSpawnY;
    if (!pSpawnRoom)
    {
        pSpawnRoom = pRoom;
        nSpawnX = nX;
        nSpawnY = nY;
    }
    else
    {
        nSpawnY = tCoord.nY;
        nSpawnX = tCoord.nX;
    }

    D2UnitStrc* pMonster = D2GAME_SpawnMonster(pGame, pSpawnRoom, nSpawnX, nSpawnY, nMonsterId, 1, -1, 0);
    if (!pMonster)
        pMonster = D2GAME_SpawnMonster(pGame, pSpawnRoom, nSpawnX, nSpawnY, nMonsterId, 1, 5, 0);
    if (!pMonster)
    {
        int nTries = 0;
        do
        {
            ++nSpawnX;
            ++nSpawnY;
            tCoord.nX = nSpawnX;
            tCoord.nY = nSpawnY;
            pFreeRoom = sub_000000014029DA80(pSpawnRoom, nSpawnX, nSpawnY);
            if (!pFreeRoom)
            {
                pFreeRoom = pRoom;
                tCoord.nX = nX;
                tCoord.nY = nY;
            }
            sub_000000014036AF70(pGame, pFreeRoom, &tCoord, 2, 0x100, &pFreeRoom);
            pSpawnRoom = pFreeRoom;
            if (!pSpawnRoom)
            {
                pSpawnRoom = pRoom;
                nSpawnX = nX;
                nSpawnY = nY;
            }
            else
            {
                nSpawnY = tCoord.nY;
                nSpawnX = tCoord.nX;
            }
            ++nTries;
            pMonster = D2GAME_SpawnMonster(pGame, pSpawnRoom, nSpawnX, nSpawnY, nMonsterId, 1, 10, 0);
        } while (!pMonster && nTries < 20);
        if (!pMonster)
            pMonster = D2GAME_SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, 1, 15, 0);
    }
    if (pMonster)
        pMonster->dwFlags |= 0x3000000;
    return pMonster;
}
