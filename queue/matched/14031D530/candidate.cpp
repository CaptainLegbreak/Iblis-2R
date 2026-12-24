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
void sub_00000001403B6450(Quest*, Event*); // 0x1403B6450

// 0x14031D530
void sub_000000014031D530(Event* event)
{
    QuestList* list = event->game->quests;
    if (!list)
        return;
    for (Quest* quest = list->first; quest; quest = quest->next) {
        if (quest->id == 11) {
            sub_00000001403B6450(quest, event);
            return;
        }
    }
}
