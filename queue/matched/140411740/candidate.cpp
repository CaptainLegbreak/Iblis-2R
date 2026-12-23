struct D2QuestDataStrc;
struct QuestControl {
    D2QuestDataStrc* first;
};
struct Game {
    unsigned char data[8664];
    QuestControl* quests;
};
struct D2QuestDataStrc {
    int id;
    Game* game;
    unsigned char reserved;
    unsigned char active;
    unsigned char state;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[155];
    unsigned char pending;
    unsigned char remaining[591];
    bool (*volatile activate)(D2QuestDataStrc*);
    D2QuestDataStrc* next;
};
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0

// 0x140411740
bool sub_0000000140411740(D2QuestDataStrc* quest)
{
    if (!quest->stage && quest->active == 1)
        QUESTS_StateDebug(quest, 1);

    QuestControl* control = quest->game->quests;
    if (control) {
        for (D2QuestDataStrc* other = control->first; other; other = other->next) {
            if (other->id == 10)
                return other->activate(other);
        }
    }
    return true;
}
