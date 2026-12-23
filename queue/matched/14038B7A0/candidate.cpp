// argument 5 of sub_000000014036BC40 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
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
    char p00[0x38];
    AiControl* pAiControl;                  // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct Quest_14038B7A0;
struct D2QuestInfoStrc
{
    Quest_14038B7A0* pLastQuest;                        // 0x00
};
struct D2GameStrc
{
    char p000[0x170];
    int dwGameFrame;                        // 0x170
    char p174[0x2064];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct QuestArg_14038B7A0
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pPlayer;                    // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    char p18[0x10];
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};
D2UnitStrc* sub_000000014036BC40(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuest, short nMonster);   // 0x000000014036BC40

struct Quest_14038B7A0
{
    int nQuestId;                           // 0x000
    char p004[0xA4];
    int nState;                             // 0x0A8
    char p0AC[7];
    bool bSpawned;                          // 0x0B3
    char p0B4[8];
    int nMonsterId;                         // 0x0BC
    char p0C0[0x70];
    MapAi* pMapAi;                          // 0x130
    char p138;
    bool bMapAiMoved;                       // 0x139
    char p13A[2];
    int nPlayerId;                          // 0x13C
    char p140[0x1D0];
    Quest_14038B7A0* pNext;                           // 0x310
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

inline Quest_14038B7A0* GetQuest(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (Quest_14038B7A0* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->pNext)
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

// Act 5 quest 0x21: remembers the player, and once makes the quest's monster at the given place and hands it its route.
// 0x000000014038B7A0
void sub_000000014038B7A0(QuestArg_14038B7A0* pArg)
{
    Quest_14038B7A0* pQuest = GetQuest(pArg->pGame, 0x21);
    if (!pQuest)
        return;
    pQuest->nPlayerId = GetUnitId(pArg->pPlayer);
    if (pQuest->nState || pQuest->bSpawned)
        return;
    D2UnitStrc* pMonster = sub_000000014036BC40(pArg->pGame, pArg->nX, pArg->nY, pArg->pRoom, 0, 0x202);
    if (!pMonster)
        return;
    pQuest->nMonsterId = pMonster->id;
    pQuest->bSpawned = true;
    MapAi** ppMapAi = GetMapAi(pMonster);
    if (pQuest->pMapAi && pQuest->pMapAi->pPosition && !pQuest->bMapAiMoved)
    {
        MoveMapAi(&pQuest->pMapAi, ppMapAi);
        pQuest->bMapAiMoved = true;
    }
}
