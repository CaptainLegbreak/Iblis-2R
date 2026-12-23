struct QuestContext {
    void* reserved;
    void* record;
};
struct D2GameStrc {
    unsigned char reserved[262];
    unsigned char objectTableIndex;
    unsigned char padding[137];
    QuestContext* context;
};
struct D2QuestDataStrc {
    int id;
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char extra[6];
    bool deferred;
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
void VisitPlayer(); // 0x14040BCD0
void sub_000000014040C230(); // 0x14040C230
struct Owner29A4E0;
void sub_000000014029A4E0(unsigned char version,Owner29A4E0* owner);   // 0x000000014029A4E0

// 0x14040C6C0
bool sub_000000014040C6C0(D2QuestDataStrc* quest)
{
    quest->flags = 0;
    quest->lastState = 1;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    if (!quest->state)
        QUESTS_StateDebug(quest, 1);
    D2GameStrc* game = quest->game;
    if (game->context->record) {
        sub_000000014029A4E0(game->objectTableIndex, (Owner29A4E0*)game->context->record);
        SUNIT_IterateUnitsOfType(game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_000000014040C230));
        return true;
    }
    quest->deferred = true;
    return false;
}
