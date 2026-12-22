struct Unit;
struct Position {
    int x;
    int y;
};
struct Quest {
    int id;
    unsigned char reserved[132];
    bool saved;
    unsigned char data[52];
    bool useSaved;
    unsigned char padding[6];
    Position position;
    unsigned char rest[580];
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

// 0x140428420
int sub_0000000140428420(Game* game, Unit* unit, Position* output)
{
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 4)
                goto found;
        }
    }
    quest = nullptr;
    found:
        ;
    if (!quest)
        return 0;
    if (!quest->useSaved) {
        UNITS_GetPosition(unit, output);
        return 1;
    }
    *output = quest->position;
    return 1;
}
