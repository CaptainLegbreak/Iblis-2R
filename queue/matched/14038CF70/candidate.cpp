struct D2GameStrc;
struct Event {
    unsigned char reserved[40];
    int oldLevel;
    int unused;
    int newLevel;
};
struct D2QuestDataStrc {
    void* callbacks;
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[137];
    unsigned char pending;
    unsigned char entering;
    unsigned char entered;
};
void VisitPlayer(); // 0x14038C3A0
void UpdatePlayer(); // 0x14038C0C0
struct D2UnitStrc;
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
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0

// 0x14038CF70
void sub_000000014038CF70(D2QuestDataStrc* quest, Event* event)
{
    int level = event->newLevel;
    if (event->oldLevel == 109 && quest->stage == 2) {
        QUESTS_StateDebug(quest, 3);
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
    if (level == 121) {
        if (quest->lastState == 1) {
            quest->flags = 0;
            quest->lastState = 2;
            SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer));
            quest->pending = 0;
        }
    } else if (level < 121 || level > 124) {
        return;
    }
    quest->entering = 0;
    quest->entered = 1;
}

