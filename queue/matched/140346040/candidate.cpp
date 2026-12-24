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
    unsigned char reserved[184];
    int mode;
    unsigned char remaining[592];
    Quest* next;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x140346040
void sub_0000000140346040(QuestEvent* event)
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
    UNITS_ChangeAnimMode(event->unit, quest->mode);
    quest->mode = 2;
}
