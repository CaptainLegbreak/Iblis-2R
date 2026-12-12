struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct QuestControl {
    unsigned char reserved[44];
    unsigned char questId;
};
struct Game {
    unsigned char reserved[8664];
    QuestControl* quests;
};
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char state;
    bool active;
    unsigned char reserved[14];
    bool monsterKilled;
    D2ActiveRoomStrc* room;
    bool timerStarted;
    bool pending;
};
struct QuestEvent {
    Game* game;
    D2UnitStrc* player;
    D2UnitStrc* target;
};

extern int questDebug; // 0x141D70684
extern const char killMessage[]; // 0x1417339F8
void LogQuest(Game*, const char*, int, int); // 0x14033F500
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0
void QUESTS_CreateTimer(Quest*, bool (*)(Game*, Quest*), int); // 0x1403669E0
bool OnQuestTimer(Game*, Quest*); // 0x14040FC00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
void VisitPlayer(); // 0x14040FA10
void UpdatePlayer(); // 0x14040FD40
void UpdateParty(); // 0x14040FDD0
void NotifyPlayer(); // 0x14036B560
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14040FE30
void ACT2Q5_Callback08_MonsterKilled(Quest* quest, QuestEvent* event)
{
    if (quest->active) {
        if (questDebug)
            LogQuest(quest->game, killMessage, 25, 4);
        QUESTS_StateDebug(quest, 2);
        if (!quest->timerStarted) {
            quest->timerStarted = true;
            QUESTS_CreateTimer(quest, OnQuestTimer, 3);
        }
        quest->pending = false;
        quest->monsterKilled = true;
        quest->room = UNITS_GetRoom(event->target);
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, VisitPlayer);
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, UpdatePlayer);
        SUNIT_IterateUnitsOfType(event->game, 0, event->target, UpdateParty);
    }
    Game* game = quest->game;
    game->quests->questId = 7;
    SUNIT_IterateUnitsOfType(game, 0, nullptr, NotifyPlayer);
}
