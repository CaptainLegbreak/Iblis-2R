struct D2GameStrc;
struct D2QuestDataStrc {
    void* callbacks;
    D2GameStrc* game;
    unsigned char state;
    bool active;
    unsigned char lastState;
    unsigned char status;
    unsigned char unknown20[8];
    unsigned char flags;
    unsigned char unknown29[31];
    int playerIds[32];
    unsigned short playerCount;
};
struct Unit {
    int type;
    int classId;
    int id;
};
struct QuestEvent {
    void* unknown[3];
    Unit* player;
};
extern int questDebug; // 0x141D70684
void LogQuest(D2GameStrc*, const char*, int, int); // 0x14033F500
void VisitPlayer(); // 0x140437580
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

// 0x140437E90
void ACT3Q1_Callback04_ItemPickedUp(D2QuestDataStrc* quest, QuestEvent* event)
{
    if (!quest->active)
        return;
    if (questDebug)
        LogQuest(quest->game, "tome acquired", 13, 4);
    quest->flags = 0;
    quest->status = 2;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    QUESTS_StateDebug(quest, 4);
    int id = -1;
    if (event->player)
        id = event->player->id;
    if (quest->playerCount >= 32)
        return;
    for (int index = 0; index < quest->playerCount; ++index) {
        if (quest->playerIds[index] == id)
            return;
    }
    quest->playerIds[quest->playerCount] = id;
    ++quest->playerCount;
}
