struct Unit {
    int type;
    int classId;
    int id;
};
struct D2GameStrc;
struct Quest {
    int id;
    D2GameStrc* game;
    unsigned char reserved;
    bool active;
    unsigned char reserved2;
    unsigned char lastState;
    unsigned char pad[8];
    unsigned char flags;
    unsigned char data[255];
    int unitId;
    unsigned char tail[496];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct D2GameStrc {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Event {
    D2GameStrc* game;
    Unit* unit;
};
void VisitPlayer(); // 0x140388FE0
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

// 0x14038BBD0
void sub_000000014038BBD0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 33)
                goto found;
        }
    }
    return;
found:
    quest->unitId = !event->unit ? -1 : event->unit->id;
    if (quest->active && quest->lastState < 2) {
        quest->flags = 0;
        quest->lastState = 2;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
}
