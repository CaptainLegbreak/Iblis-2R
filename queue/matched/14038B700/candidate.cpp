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
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x14038B700
void sub_000000014038B700(Event* event)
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
    sub_0000000140336310(game, event->unit, 7, game->frame + 25, nullptr, 0, 0, 0);
}
