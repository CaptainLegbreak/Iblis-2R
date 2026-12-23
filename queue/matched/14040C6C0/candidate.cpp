struct QuestContext {
    void* reserved;
    void* record;
};
struct Game {
    unsigned char reserved[262];
    unsigned char objectTableIndex;
    unsigned char padding[137];
    QuestContext* context;
};
struct Quest {
    int id;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char extra[6];
    bool deferred;
};
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
void VisitPlayer(); // 0x14040BCD0
void sub_000000014040C230(); // 0x14040C230
struct Owner29A4E0;
void sub_000000014029A4E0(unsigned char version,Owner29A4E0* owner);   // 0x000000014029A4E0

// 0x14040C6C0
bool sub_000000014040C6C0(Quest* quest)
{
    quest->flags = 0;
    quest->lastState = 1;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    if (!quest->state)
        QUESTS_StateDebug(quest, 1);
    Game* game = quest->game;
    if (game->context->record) {
        sub_000000014029A4E0(game->objectTableIndex, (Owner29A4E0*)game->context->record);
        SUNIT_IterateUnitsOfType(game, 0, nullptr, sub_000000014040C230);
        return true;
    }
    quest->deferred = true;
    return false;
}
