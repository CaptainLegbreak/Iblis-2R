struct Unit {
    int type;
    int classId;
    int id;
};
struct D2QuestDataStrc {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char padding[17];
    bool timerStarted;
    bool objectLoaded;
    unsigned char extra[6];
    bool opened;
    bool pending;
    unsigned char data[19];
    int objectGuid40;
    unsigned char tail[716];
    D2QuestDataStrc* next;
};
struct QuestList {
    D2QuestDataStrc* first;
};
struct D2GameStrc {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Event {
    D2GameStrc* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

void QUESTS_CreateTimer(D2QuestDataStrc*, bool (*)(D2GameStrc*, D2QuestDataStrc*), int); // 0x1403669E0
bool sub_0000000140411B50(D2GameStrc*, D2QuestDataStrc*); // 0x140411B50

// 0x140411FC0
void sub_0000000140411FC0(Event* event)
{
    QuestList* list = event->game->quests;
    D2QuestDataStrc* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 13)
                goto found;
        }
    }
    return;
found:
    quest->objectLoaded = true;
    quest->objectGuid40 = !event->unit ? -1 : event->unit->id;
    if (quest->pending && !quest->timerStarted && !quest->opened) {
        QUESTS_CreateTimer(quest, sub_0000000140411B50, 1);
        quest->timerStarted = true;
        UNITS_ChangeAnimMode(event->unit, 2);
    } else if (quest->opened) {
        UNITS_ChangeAnimMode(event->unit, 2);
    }
}
