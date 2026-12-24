struct Unit {
    int type;
    int classId;
    int id;
};
struct Quest {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char padding[26];
    bool enabled;
    unsigned char tail[739];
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
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x1403F38A0
void sub_00000001403F38A0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 19)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (quest->enabled)
        UNITS_ChangeAnimMode(event->unit, 2);
}
