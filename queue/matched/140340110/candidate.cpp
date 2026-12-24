struct Unit {
    int type;
    int classId;
    int id;
};
struct Game;
struct Quest {
    int id;
    Game* game;
    unsigned char reserved;
    bool active;
    unsigned char padding[178];
    bool objectScheduled;
    unsigned char data[83];
    int objectGuid118;
    unsigned char tail[500];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
    unsigned char extra[8292];
    QuestList* quests;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x140340110
void sub_0000000140340110(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 33)
                goto found;
        }
    }
    return;
found:
    if (!quest->active)
        return;
    quest->objectGuid118 = !event->unit ? -1 : event->unit->id;
    if (quest->objectScheduled)
        return;
    Game* game = quest->game;
    sub_00000001402EC000(game, event->unit, 7, game->frame + 25, nullptr, 0, 0, 0);
}
