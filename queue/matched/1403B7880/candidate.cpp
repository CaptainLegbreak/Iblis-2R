struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct QuestControl {
    unsigned char reserved[44];
    unsigned char questId;
};
struct D2GameStrc {
    unsigned char reserved[8664];
    QuestControl* quests;
};
struct D2QuestDataStrc {
    void* callbacks;
    D2GameStrc* pGame;
    unsigned char state;
    bool bNotIntro;
    unsigned char reserved[14];
    bool monsterKilled;
    D2ActiveRoomStrc* room;
    bool b30;
    bool b31;
};
struct QuestEvent {
    D2GameStrc* game;
    D2UnitStrc* player;
    D2UnitStrc* target;
};

struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void QUESTS_CreateTimer(D2QuestDataStrc*, bool (*)(D2GameStrc*, D2QuestDataStrc*), int); // 0x14031B570
bool OnQuestTimer(D2GameStrc*, D2QuestDataStrc*); // 0x1403B7650
// iblis: differs the same object, seen through the types this unit names
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
int VisitPlayer(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x00000001403B7460
struct Unit_1403B7790;
int UpdatePlayer(D2GameStrc* arg1, Unit_1403B7790* arg2);   // 0x00000001403B7790
int UpdateParty(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x00000001403B7820
int NotifyPlayer(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x0000000140320170
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0

// 0x1403B7880
void ACT2Q5_Callback08_MonsterKilled(D2QuestDataStrc* quest, QuestEvent* event)
{
    if (quest->bNotIntro) {
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(quest->pGame), "killed summoner for quest");
        QUESTS_SetState_Inline(quest, 2);
        if (!quest->b30) {
            quest->b30 = true;
            QUESTS_CreateTimer(quest, OnQuestTimer, 3);
        }
        quest->b31 = false;
        quest->monsterKilled = true;
        quest->room = UNITS_GetRoom(event->target);
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer));
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdateParty));
    }
    D2GameStrc* pGame = quest->pGame;
    pGame->quests->questId = 7;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(NotifyPlayer));
}
