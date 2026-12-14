struct Unit_14038F1A0 {
    int type;
    int classId;
    int id;
};
struct Quest_14038F1A0 {
    int id;                         // 0x00
    unsigned char reserved[0x30];
    int objectIds[3];               // 0x34
    unsigned char pad40[0x10];
    int objectModes[3];             // 0x50
    unsigned char tail[0x310 - 0x5C];
    Quest_14038F1A0* next;          // 0x310
};
struct QuestList_14038F1A0 {
    Quest_14038F1A0* first;
};
struct Game_14038F1A0 {
    unsigned char reserved[8664];
    QuestList_14038F1A0* quests;    // 0x21D8
};
struct Event_14038F1A0 {
    Game_14038F1A0* game;
    Unit_14038F1A0* unit;
};
void sub_000000014027F320(Unit_14038F1A0*, int); // 0x14027F320

// 0x000000014038F1A0
void sub_000000014038F1A0(Event_14038F1A0* event)
{
    QuestList_14038F1A0* list = event->game->quests;
    Quest_14038F1A0* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 35)
                goto found;
        }
    }
    quest = nullptr;
found:
    quest->objectIds[2] = !event->unit ? -1 : event->unit->id;
    Unit_14038F1A0* unit = event->unit;
    if (!unit)
        return;
    int index;
    switch (unit->classId) {
    case 474:
        index = 1;
        break;
    case 475:
        index = 0;
        break;
    case 476:
        index = 2;
        break;
    default:
        return;
    }
    sub_000000014027F320(unit, quest->objectModes[index]);
}
