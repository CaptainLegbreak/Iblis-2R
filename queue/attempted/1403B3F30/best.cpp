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
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x000000014031BB80
struct D2UnitStrc;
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
void VisitPlayer(); // 0x1403B34D0
void sub_00000001403B3AA0(); // 0x1403B3AA0
struct Owner29A4E0;
void sub_00000001402527C0(unsigned char version,Owner29A4E0* owner);   // 0x00000001402527C0

// 0x1403B3F30
bool sub_00000001403B3F30(D2QuestDataStrc* quest)
{
    quest->flags = 0;
    quest->lastState = 1;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    if (!quest->state)
        QUESTS_StateDebug(quest, 1);
    D2GameStrc* game = quest->game;
    if (game->context->record) {
        sub_00000001402527C0(game->objectTableIndex, (Owner29A4E0*)game->context->record);
        SUNIT_IterateUnitsOfType(game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_00000001403B3AA0));
        return true;
    }
    quest->deferred = true;
    return false;
}
