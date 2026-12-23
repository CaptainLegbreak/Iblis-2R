struct Quest;
struct QuestControl {
    Quest* first;
};
struct D2GameStrc {
    unsigned char data[8664];
    QuestControl* quests;
};
struct Quest {
    int id;
    D2GameStrc* volatile game;
    unsigned char reserved;
    unsigned char active;
    unsigned char state;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[155];
    volatile unsigned char pending;
    unsigned char remaining[599];
    Quest* next;
};
void VisitPlayer(); // 0x14038FA60
void UpdatePlayer(); // 0x14038FD00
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

// 0x140390EC0
bool sub_0000000140390EC0(Quest* source)
{
    D2GameStrc* game = source->game;
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 36)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (quest->active && !quest->stage) {
        quest->pending = 1;
        quest->lastState = 1;
        quest->stage = 2;
        quest->flags = 0;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer));
    }
    return true;
}
