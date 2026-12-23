extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
    unsigned char unused;
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char extra[5];
    bool started;
    bool deferred;
    unsigned char unknown;
    bool objectLoaded;
    int mode28;
    int remaining; // Quest 10 uses this slot for the object ID.
    unsigned char tail[736];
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

bool CanStart(Quest*); // 0x14040C6C0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
void VisitPlayer(); // 0x14040BCD0

// 0x140368960
void sub_0000000140368960(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 10)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (!quest) {
        if (!event->unit || event->unit->mode != 2)
            UNITS_ChangeAnimMode(event->unit, 2);
        return;
    }
    quest->objectLoaded = true;
    quest->remaining = !event->unit ? -1 : event->unit->id;
    // Keep the object ID store before reading the quest state.
    _ReadWriteBarrier();
    if (quest->active == 1) {
        if (quest->state <= 1) {
            if (!CanStart(quest))
                quest->deferred = true;
            else
                quest->started = true;
            quest->state = 3;
            quest->flags = 0;
        }
        if (!quest->lastState) {
            quest->flags = 0;
            quest->lastState = 2;
            SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        }
    }
    UNITS_ChangeAnimMode(event->unit, quest->mode28);
}
