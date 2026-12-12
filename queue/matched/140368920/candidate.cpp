struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
struct Game;
struct Quest {
    int id;
    Game* game;
    unsigned char reserved[768];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_000000014040EA90(Quest*, Event*); // 0x14040EA90

// 0x140368920
void sub_0000000140368920(Event* event)
{
    QuestList* list = event->game->quests;
    if (!list)
        return;
    for (Quest* quest = list->first; quest; quest = quest->next) {
        if (quest->id == 11) {
            sub_000000014040EA90(quest, event);
            return;
        }
    }
}
