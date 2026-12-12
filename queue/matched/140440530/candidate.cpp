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
    unsigned char padding[16];
    bool started;
    unsigned char data[5];
    int objectGuid;
    int unused;
    int objectMode;
    unsigned char tail[732];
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
void sub_000000014027F320(Unit*, int); // 0x14027F320

void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x140440530
void sub_0000000140440530(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 20)
                goto found;
        }
    }
    return;
found:
    quest->started = true;
    quest->objectGuid = !event->unit ? -1 : event->unit->id;
    sub_000000014027F320(event->unit, quest->objectMode);
    if (quest->objectMode == 2)
        return;
    Game* game = event->game;
    sub_0000000140336310(game, event->unit, 7, game->frame + 20, nullptr, 0, 0, 0);
}
