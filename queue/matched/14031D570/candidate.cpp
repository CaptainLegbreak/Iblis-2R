extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
struct D2GameStrc;
struct Quest {
    int id;
    D2GameStrc* game;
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
struct D2GameStrc {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Event {
    D2GameStrc* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

bool CanStart(Quest*); // 0x1403B3F30
struct D2UnitStrc;
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
void VisitPlayer(); // 0x1403B34D0

// 0x14031D570
void sub_000000014031D570(Event* event)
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
            SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
        }
    }
    UNITS_ChangeAnimMode(event->unit, quest->mode28);
}
