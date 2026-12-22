struct Unit;
struct Position {
    int x;
    int y;
};
struct Quest {
    int id;
    unsigned char reserved[160];
    int enabled;
    unsigned char data[41];
    bool useSaved;
    unsigned char padding[18];
    Position position;
    unsigned char rest[548];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
void UNITS_GetPosition(Unit*, Position*); // 0x14027E6D0

// 0x14038BAA0
int sub_000000014038BAA0(Game* game, Unit* unit, Position* output)
{
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 33)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (!quest || !quest->enabled)
        return 0;
    if (!quest->useSaved) {
        UNITS_GetPosition(unit, output);
        return 1;
    }
    *output = quest->position;
    return 1;
}
