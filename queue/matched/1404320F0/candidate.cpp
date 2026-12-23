struct D2GameStrc;
struct D2UnitStrc;

typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_00000001404318D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404318D0

struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    int nSubtileX;                          // 0x80
    int nSubtileY;                          // 0x84
    int nSubtileWidth;                      // 0x88
    int nSubtileHeight;                     // 0x8C
    char unk0x90[0xB0 - 0x90];
    D2ActiveRoomStrc* pRoomNext;            // 0xB0
};

struct D2DrlgMiscStrc
{
    char unk0x00[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x18
};

struct D2DrlgActStrc
{
    char unk0x00[0x18];
    D2DrlgMiscStrc* pDrlg;                  // 0x18
};

struct D2GameStrc
{
    char unk0x000[0x178];
    D2DrlgActStrc* pAct[5];                 // 0x178
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2Act4Quest1Strc
{
    char unk0x00[0x04];
    D2CoordStrc tCoords;                    // 0x04
    char unk0x0C[0x01];
    bool bIzualGhostIsSpawning;             // 0x0D
    char unk0x0E[0x02];
    bool bNeedToSpawnIzualGhost;            // 0x10
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x03];
    unsigned char nState;               // 0x13
    unsigned char fState;                   // 0x14
    char unk0x15[0x07];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x03];
    D2Act4Quest1Strc tData;                 // 0x20
};

struct SpawnArgs_140430680
{
    void* pGame;                             // 0x00
    D2ActiveRoomStrc* pRoom;                 // 0x08
    void* p10;                            // 0x10
    int n18;                                 // 0x18
    int n1C;                            // 0x1C
    int n20;                               // 0x20
    int nX;                                  // 0x24
    int nY;                                  // 0x28
    int n2C;                              // 0x2C
    unsigned short n30;                   // 0x30
    unsigned short unknown;                 // 0x32
    unsigned int unknown2;                  // 0x34
    void* extra = nullptr;                  // 0x38
};
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30

inline void* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nMode, int nValue, unsigned short nFlags)
{
    SpawnArgs_140430680 tArgs;
    tArgs.n20 = 0;
    tArgs.n18 = nMonsterId;
    tArgs.n1C = nMode;
    tArgs.pRoom = pRoom;
    tArgs.n2C = nValue;
    tArgs.pGame = pGame;
    tArgs.p10 = nullptr;
    tArgs.n30 = nFlags;
    tArgs.nX = nX;
    tArgs.nY = nY;
    return Spawn(&tArgs);
}

inline D2ActiveRoomStrc* DUNGEON_FindRoomBySubtileCoordinates(D2DrlgActStrc* pAct, int nX, int nY)
{
    if (!pAct->pDrlg)
        return nullptr;
    for (D2ActiveRoomStrc* pRoom = pAct->pDrlg->pRoom; pRoom; pRoom = pRoom->pRoomNext)
    {
        if (nX >= pRoom->nSubtileX && nX < pRoom->nSubtileX + pRoom->nSubtileWidth && nY >= pRoom->nSubtileY && nY < pRoom->nSubtileY + pRoom->nSubtileHeight)
            return pRoom;
    }
    return nullptr;
}

// ACT4Q1_SpawnIzualGhost (Iblis-Codex): sends the quest's new state to the players and makes Izual's ghost where he fell.
// 0x00000001404320F0
bool sub_00000001404320F0(D2GameStrc* pGame, D2QuestDataStrc* pQuest)
{
    D2Act4Quest1Strc* pQuestDataEx = &pQuest->tData;
    if (pQuest->fState == 4 && pQuest->nState != 4 && pQuest->nState != 13)
    {
        pQuest->nStatusFlags = 0;
        pQuest->nState = 3;
        SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, (UnitCallback_140378CE0)sub_00000001404318D0);
    }
    if (pQuestDataEx->bNeedToSpawnIzualGhost)
    {
        pQuestDataEx->bNeedToSpawnIzualGhost = false;
        if (D2ActiveRoomStrc* pRoom = DUNGEON_FindRoomBySubtileCoordinates(pGame->pAct[3], pQuestDataEx->tCoords.nX, pQuestDataEx->tCoords.nY))
        {
            if (!D2GAME_SpawnMonster(pGame, pRoom, pQuestDataEx->tCoords.nX, pQuestDataEx->tCoords.nY, 0x196, 8, -1, 0)
                && !D2GAME_SpawnMonster(pGame, pRoom, pQuestDataEx->tCoords.nX, pQuestDataEx->tCoords.nY, 0x196, 8, 3, 0))
                D2GAME_SpawnMonster(pGame, pRoom, pQuestDataEx->tCoords.nX, pQuestDataEx->tCoords.nY, 0x196, 8, 5, 0);
        }
    }
    pQuestDataEx->bIzualGhostIsSpawning = false;
    return true;
}
