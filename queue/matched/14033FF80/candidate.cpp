// argument 5 of sub_0000000140320850 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct D2ActiveRoomStrc;
struct MapAi
{
    int nNodes;                             // 0x00
    void* pPosition;                        // 0x08
};
struct AiControl
{
    char p00[0x78];
    MapAi* pMapAi;                          // 0x78
};
struct D2MonsterDataStrc
{
    char p00[0x30];
    AiControl* pAiControl;                  // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct Quest_14033FF80;
struct D2QuestInfoStrc
{
    Quest_14033FF80* pLastQuest;                        // 0x00
};
struct D2GameStrc
{
    char p000[0x170];
    int frame;                        // 0x170
    char p174[0x2064];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct QuestArg_14033FF80
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pPlayer;                    // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    char p18[0x10];
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};
D2UnitStrc* sub_0000000140320850(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuest, short nMonster);   // 0x0000000140320850
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x00000001402EC000
struct State_14033DD50;
bool sub_000000014033DD50(State_14033DD50* pState);   // 0x000000014033DD50

struct Quest_14033FF80
{
    int nQuestId;                           // 0x000
    char p004[0xA0];
    union
    {
        int nState;                         // 0x0A4
        struct
        {
            char p0A4[3];
            bool bFlagA7;                   // 0x0A7
        };
    };
    char p0A8[9];
    bool bSpawned;                          // 0x0B1
    char p0B2[2];
    int nMonsterId;                         // 0x0B4
    char p0B8[0x49];
    bool bPlayerSeen;                       // 0x101
    char p102[2];
    int nPlayerId;                          // 0x104
    int nX;                                 // 0x108
    int nY;                                 // 0x10C
    char p110[0x18];
    MapAi* pMapAi;                          // 0x128
    char p130[8];
    bool bMapAiMoved;                       // 0x138
    char p139[0x1D7];
    Quest_14033FF80* pNext;                           // 0x310
};

inline AiControl* GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return nullptr;
    return pMonsterData->pAiControl;
}

inline MapAi** GetMapAi(D2UnitStrc* pUnit)
{
    return &GetAiControl(pUnit)->pMapAi;
}

inline void MoveMapAi(MapAi** ppFrom, MapAi** ppTo)
{
    *ppTo = *ppFrom;
    *ppFrom = nullptr;
}

inline Quest_14033FF80* GetQuest(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (Quest_14033FF80* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->pNext)
        if (pQuest->nQuestId == nQuestId)
            return pQuest;
    return nullptr;
}

inline int GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

// Act 5 quest 0x21: remembers the player and the place, and once makes the quest's monster there and hands it its
// route. While quest 0x22 runs, the player also gets a timed event.
// 0x000000014033FF80
void sub_000000014033FF80(QuestArg_14033FF80* pArg)
{
    Quest_14033FF80* pQuest = GetQuest(pArg->pGame, 0x21);
    if (pQuest)
    {
        pQuest->nPlayerId = GetUnitId(pArg->pPlayer);
        pQuest->bPlayerSeen = true;
        pQuest->nX = pArg->nX;
        pQuest->nY = pArg->nY;
        if (pQuest->nState == 2)
        {
            sub_000000014033DD50(reinterpret_cast<State_14033DD50*>(pQuest));
            if (!pQuest->bSpawned)
            {
                D2UnitStrc* pMonster = sub_0000000140320850(pArg->pGame, pArg->nX, pArg->nY, pArg->pRoom, 0, 0x200);
                if (pMonster)
                {
                    pQuest->nMonsterId = pMonster->id;
                    pQuest->bSpawned = true;
                    MapAi** ppMapAi = GetMapAi(pMonster);
                    if (pQuest->pMapAi && pQuest->pMapAi->pPosition && !pQuest->bMapAiMoved)
                    {
                        MoveMapAi(&pQuest->pMapAi, ppMapAi);
                        pQuest->bMapAiMoved = true;
                    }
                }
            }
        }
    }
    Quest_14033FF80* pNextQuest = GetQuest(pArg->pGame, 0x22);
    if (pNextQuest && pNextQuest->bFlagA7)
        Event(pArg->pGame, pArg->pPlayer, 7, pArg->pGame->frame + 12, nullptr, 0, 0, 0);
}
