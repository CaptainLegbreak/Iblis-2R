// 0x00000001405A0740  Source/D2Game/Quests/a2q1.cpp
// Based on Iblis-Codex ACT2Q1_OnRadamentActivated (Source/D2Game/QUESTS/a2q1.cpp): a player reached Radament's lair
// (sewers level 3); the quest steps to state 3 and cycles the players' status, then every player's quest flags are
// updated. In D2R the quest's extra data sits inside the quest object at +0x20.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
typedef void (*QUESTCALLBACK)();

struct D2Act2Quest1Strc
{
    char _unk0x00[0x11];
    unsigned char bRadamentStatusIterated;           // +0x11
};

struct D2QuestDataStrc
{
    char _unk0x000[0x8];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x010[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x012[0x1];
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x015[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x01D[0x3];
    D2Act2Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x032[0x280 - 0x32];
    QUESTCALLBACK pCallback2;                        // +0x280  (1.14d pCallback[2])
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int sub_00000001405A7050(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A7050
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_00000001405A2D80(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A2D80

// 0x00000001405A0740
void ACT2Q1_OnRadamentActivated(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 8);
    if (!pQuestData || pQuestData->bNotIntro != 1 || (pQuestData->fState >= 3u && pQuestData->fLastState >= 2u))
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (DUNGEON_GetLevelIdFromRoom(pRoom) != 49)
    {
        return;
    }

    pQuestData->pCallback2 = nullptr;

    bool bStepped = false;
    if (pQuestData->fState < 3)
    {
        bStepped = true;
#line 668 "D2Game\\src\\Quests\\a2q1.cpp"
        QUESTS_StateDebug(pQuestData, 3, __FILE__, __LINE__);
    }

    if (pQuestData->fLastState < 2)
    {
        D2Act2Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
        pQuestData->nStatusFlags = 0;

        bool bIterate = false;
        if (!pQuestDataEx->bRadamentStatusIterated)
        {
            pQuestDataEx->bRadamentStatusIterated = 1;
            bIterate = true;
        }
        QUESTS_UnitIterate(pQuestData, 2, nullptr, sub_00000001405A7050, bIterate);
    }
    else if (!bStepped)
    {
        return;
    }
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A2D80);
}
