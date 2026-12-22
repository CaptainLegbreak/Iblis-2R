struct Unit {
    int type;
    int classId;
    int id;
};
struct Quest {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char data[74];
    int unitId;
    int padding;
    unsigned short mode;
    unsigned char tail[682];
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
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

// 0x14040EE20
void sub_000000014040EE20(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 11)
                goto found;
        }
    }
    return;
found:
    UNITS_ChangeAnimMode(event->unit, quest->mode);
    quest->unitId = !event->unit ? -1 : event->unit->id;
}
