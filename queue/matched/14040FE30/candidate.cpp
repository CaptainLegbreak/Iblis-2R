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
    D2GameStrc* game;
    unsigned char state;
    bool active;
    unsigned char reserved[14];
    bool monsterKilled;
    D2ActiveRoomStrc* room;
    bool timerStarted;
    bool pending;
};
struct QuestEvent {
    D2GameStrc* game;
    D2UnitStrc* player;
    D2UnitStrc* target;
};

extern int questDebug; // 0x141D70684
void LogQuest(D2GameStrc*, const char*, int, int); // 0x14033F500
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void QUESTS_CreateTimer(D2QuestDataStrc*, bool (*)(D2GameStrc*, D2QuestDataStrc*), int); // 0x1403669E0
bool OnQuestTimer(D2GameStrc*, D2QuestDataStrc*); // 0x14040FC00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
void VisitPlayer(); // 0x14040FA10
void UpdatePlayer(); // 0x14040FD40
void UpdateParty(); // 0x14040FDD0
void NotifyPlayer(); // 0x14036B560
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0

// 0x14040FE30
void ACT2Q5_Callback08_MonsterKilled(D2QuestDataStrc* quest, QuestEvent* event)
{
    if (quest->active) {
        if (questDebug)
            LogQuest(quest->game, "killed summoner for quest", 25, 4);
        QUESTS_StateDebug(quest, 2);
        if (!quest->timerStarted) {
            quest->timerStarted = true;
            QUESTS_CreateTimer(quest, OnQuestTimer, 3);
        }
        quest->pending = false;
        quest->monsterKilled = true;
        quest->room = UNITS_GetRoom(event->target);
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer));
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdateParty));
    }
    D2GameStrc* game = quest->game;
    game->quests->questId = 7;
    SUNIT_IterateUnitsOfType(game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(NotifyPlayer));
}
