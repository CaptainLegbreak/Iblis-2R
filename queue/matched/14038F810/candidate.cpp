struct Unit {
    int type;
    int classId;
    int id;
};
struct Quest {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char padding[14];
    unsigned char blocked;
    unsigned char data[87];
    bool initialized;
    unsigned char extra[3];
    int unitId;
    int mode;
    unsigned char tail[652];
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

// 0x14038F810
void sub_000000014038F810(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 35)
                goto found;
        }
    }
    quest = nullptr;
found:
    quest->initialized = true;
    quest->unitId = !event->unit ? -1 : event->unit->id;
    UNITS_ChangeAnimMode(event->unit, quest->mode);
    if (!quest->blocked && quest->mode != 2) {
        quest->mode = 2;
        UNITS_ChangeAnimMode(event->unit, 1);
    }
}
