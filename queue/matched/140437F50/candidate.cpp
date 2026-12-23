struct D2GameStrc;
struct Unit {
    int type;
    int classId;
    int id;
};
struct D2QuestDataStrc {
    int id;
    D2GameStrc* game;
    unsigned char reserved;
    bool active;
    unsigned char unused;
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char extra[31];
    int playerIds[32];
    unsigned short playerCount;
};
struct Event {
    unsigned char reserved[24];
    Unit* player;
};
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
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
void VisitPlayer(); // 0x140437580

// 0x140437F50
void sub_0000000140437F50(D2QuestDataStrc* quest, Event* event)
{
    int id = !event->player ? -1 : event->player->id;
    int count = quest->playerCount;
    unsigned int i = 0;
    if (count) {
        int* player = quest->playerIds;
        do {
            if (*player == id) {
                if (i != quest->playerCount - 1)
                    quest->playerIds[i] = quest->playerIds[quest->playerCount - 1];
                --quest->playerCount;
                break;
            }
            ++i;
            ++player;
        } while ((int)i < count);
    }
    if (quest->active) {
        QUESTS_StateDebug(quest, 3);
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
}
