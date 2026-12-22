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
    unsigned char reserved;
    unsigned char active;
    unsigned char padding[66];
    int guid4;
    unsigned char extra[16];
    bool placed4;
    unsigned char data[11];
    int count; // Quest 4 stores the object mode here.
    unsigned char tail[664];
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

// 0x140368AD0
void sub_0000000140368AD0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 4)
                goto found;
        }
    }
    {
        if (!event->unit || event->unit->mode != 2)
            UNITS_ChangeAnimMode(event->unit, 2);
        return;
    }
found:
    UNITS_ChangeAnimMode(event->unit, quest->count);
    quest->placed4 = true;
    quest->guid4 = !event->unit ? -1 : event->unit->id;
}
