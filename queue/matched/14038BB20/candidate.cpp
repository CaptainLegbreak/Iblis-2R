struct Quest;
struct QuestControl {
    Quest* first;
};
struct Game {
    unsigned char data[8664];
    QuestControl* quests;
};
struct Unit;
struct Quest {
    int id;
    unsigned char reserved[224];
    unsigned char record[28];
    unsigned char updated;
    unsigned char remaining[527];
    Quest* next;
};
void sub_000000014027E6D0(Unit*, void*); // 0x14027E6D0

// 0x14038BB20
int sub_000000014038BB20(Game* game, Unit* unit)
{
    if (game->quests) {
        for (Quest* quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 33) {
                sub_000000014027E6D0(unit, quest->record);
                quest->updated = 1;
                return 1;
            }
        }
    }
    return 0;
}
