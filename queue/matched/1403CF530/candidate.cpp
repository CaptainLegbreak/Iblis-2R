// Sets an object's mode from quest 4's record: without the quest the object goes to mode 2 (unless it is already
// there); with it, the quest is marked as having touched the object and the object takes the quest's stored mode,
// or mode 1 (also stored) when the quest is inactive or already done with it.
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
struct Game;
struct Quest_1403CF530 {
    int id;                         // 0x00
    Game* game;                     // 0x08
    unsigned char reserved;         // 0x10
    unsigned char active;           // 0x11
    unsigned char padding12[0x67 - 0x12];
    bool touched;                   // 0x67
    unsigned char padding68[0x70 - 0x68];
    bool done;                      // 0x70
    unsigned char padding71[0x78 - 0x71];
    int mode;                       // 0x78
    unsigned char tail[0x310 - 0x7C];
    Quest_1403CF530* next;          // 0x310
};
struct QuestList_1403CF530 {
    Quest_1403CF530* first;
};
struct Game {
    unsigned char reserved[0x21D8];
    QuestList_1403CF530* quests;    // 0x21D8
};
struct Event {
    Game* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x1403CF530
void sub_00000001403CF530(Event* event)
{
    QuestList_1403CF530* list = event->game->quests;
    Quest_1403CF530* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 4) {
                quest->touched = true;
                goto found;
            }
        }
    }
    {
        if (!event->unit || event->unit->mode != 2)
            UNITS_ChangeAnimMode(event->unit, 2);
        return;
    }
found:
    int mode;
    if (quest->active && !quest->done) {
        mode = quest->mode;
    } else {
        mode = 1;
        quest->mode = mode;
    }
    UNITS_ChangeAnimMode(event->unit, mode);
}
