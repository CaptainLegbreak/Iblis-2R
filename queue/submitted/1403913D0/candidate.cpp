struct Quest;
struct QuestControl {
    Quest* first;
};
struct Game {
    unsigned char data[8664];
    QuestControl* quests;
};
struct Unit;
struct QuestEvent {
    Game* game;
    Unit* unit;
};
struct Quest {
    int id;
    unsigned char reserved[192];
    int mode;
    unsigned char remaining[584];
    Quest* next;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320

// 0x1403913D0
void sub_00000001403913D0(QuestEvent* event)
{
    Quest* quest;
    if (event->game->quests) {
        for (quest = event->game->quests->first; quest; quest = quest->next) {
            if (quest->id == 36)
                goto found;
        }
    }
    quest = nullptr;
found:
    sub_000000014027F320(event->unit, quest->mode);
    quest->mode = 2;
}
