struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x0D];
    unsigned char bNotIntro;                // 0x11
    char unk0x12[0x0E];
    unsigned char ancientsDefeated;                      // 0x20
    char unk0x21[0x0A];
    unsigned char opened;                      // 0x2B
    unsigned char pending;                      // 0x2C
    char unk0x2D[0x79];
    unsigned char bA6;                      // 0xA6
    char unk0xA7[0x269];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc { D2QuestDataStrc* pLastQuest; };
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc;
struct D2DrlgLevelStrc { char unk0x00[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char unk0x00[0x90]; D2DrlgLevelStrc* pLevel; };
struct D2ActiveRoomStrc { char unk0x00[0x18]; D2DrlgRoomStrc* pDrlgRoom; };
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}
inline int ACT2Q6_IsDurielsLairClosed(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    if (!pQuestData)
        return 0;
    if (pQuestData->bNotIntro)
        return pQuestData->opened == 0;
    return 0;
}
inline int ACT3Q5_IsDuranceOfHateClosed(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom && pRoom->pDrlgRoom->pLevel->nLevelId == 101 || !pQuestData)
        return 0;
    return pQuestData->pending == 0;
}
inline int ACT5Q5_IsArreatSummitClosed(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
    if (pQuestData->bNotIntro)
        return pQuestData->ancientsDefeated == 0;
    return 0;
}
inline int ACT5Q6_IsWorldStoneChamberClosed(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 36);
    if (pQuestData && pQuestData->bA6 == 1)
        return 0;
    return 1;
}

// QUESTS_LevelWarpCheck (Quests.cpp; shape from D2MOO, credit): whether a quest still closes the way into the level.
// 0x000000014036BF40
int sub_000000014036BF40(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nSourceLevel, int nTargetLevel)
{
    switch (nTargetLevel)
    {
    case 73:
        return ACT2Q6_IsDurielsLairClosed(pGame);
    case 100:
        return ACT3Q5_IsDuranceOfHateClosed(pGame, pPlayer);
    case 118:
    case 128:
        if (nSourceLevel == 120)
            return ACT5Q5_IsArreatSummitClosed(pGame);
        return 0;
    case 132:
        return ACT5Q6_IsWorldStoneChamberClosed(pGame);
    default:
        break;
    }
    return 0;
}
