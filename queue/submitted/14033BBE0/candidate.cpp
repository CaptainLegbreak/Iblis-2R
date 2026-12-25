struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2MapAIStrc
{
    int nPositions;                         // 0x00
    void* pPosition;                        // 0x08
};
struct D2QuestDataStrc
{
    int id;                           // 0x000
    char unk0x004[0x1C];
    D2MapAIStrc* pMapAI;                    // 0x020
    char unk0x028[0x10];
    int nMonsterGUID;                         // 0x30
    char unk0x03C[1];
    bool bPlaced;                          // 0x03D
    char unk0x03E[1];
    bool bPathTaken;                        // 0x03F
    char unk0x040[0x310 - 0x40];
    D2QuestDataStrc* next;                 // 0x310
};
struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;                // 0x00
};
struct D2GameStrc
{
    char unk0x0000[0x21D8];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};
struct D2AiControlStrc
{
    char unk0x00[0x78];
    D2MapAIStrc* pMapAI;                    // 0x78
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x124 - 0x18];
    unsigned int dwFlags2;                  // 0x124
};
void sub_000000014031FB80(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nAct, int nLine);   // 0x000000014031FB80
// iblis: differs all eight parameters; the last two (the act and a source line) are never stored and only keep their room in the frame
struct SpawnArgs_1403E4640
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x30
};
void* D2GAME_SpawnNormalMonster(SpawnArgs_1403E4640* pArgs);   // 0x00000001403E3D80

// The helpers defined inline have no call here: the link inlined them.
inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_1403E4640 t;
    t.p38 = nullptr;
    t.n20 = 0;
    t.n18 = nClassId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return static_cast<D2UnitStrc*>(D2GAME_SpawnNormalMonster(&t));
}
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pFirst; pQuest; pQuest = pQuest->next)
        if (pQuest->id == nQuest)
            return pQuest;
    return nullptr;
}
inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

struct SpawnPoint_14033BBE0
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[8];
    D2ActiveRoomStrc* pRoom;                // 0x10
    char unk0x18[0x10];
    D2CoordStrc tCoord;                     // 0x28
};

// Places the quest's monster (class 511) near the point, once, and hands it the path kept for it.
// 0x000000014033BBE0
void sub_000000014033BBE0(SpawnPoint_14033BBE0* pPoint)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pPoint->pGame, 31);
    if (!pQuest || pQuest->bPlaced)
        return;
    D2CoordStrc tCoord;
    tCoord.nX = pPoint->tCoord.nX;
    tCoord.nY = pPoint->tCoord.nY;
    D2ActiveRoomStrc* pRoom;
    // non-original: the game goes first here; link-time code generation dropped that argument, so nothing is set up for it
    sub_000000014031FB80(nullptr, pPoint->pRoom, &tCoord, 2, 0x100, &pRoom, 5, 1);
    if (!pRoom)
        return;
    D2UnitStrc* pMonster = D2GAME_SpawnMonster(pPoint->pGame, pRoom, tCoord.nX, tCoord.nY, 511, 1, 5, 0);
    if (!pMonster)
        return;
    pQuest->bPlaced = true;
    pQuest->nMonsterGUID = pMonster->id;
    pMonster->dwFlags2 |= 0x3000000;
    if (pQuest->pMapAI && pQuest->pMapAI->pPosition && !pQuest->bPathTaken)
    {
        MONSTERS_GetAiControl(pMonster)->pMapAI = pQuest->pMapAI;
        pQuest->pMapAI = nullptr;
        pQuest->bPathTaken = true;
    }
}
