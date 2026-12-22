extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Quest 3's object event: without the quest, puts the unit in mode 2 unless it is there already; with it, marks the
// object loaded, keeps the unit's id, and sets the unit to the quest's stored mode (2 while the quest is inactive).
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
struct Quest_140368A40 {
    int id;                                 // 0x00
    char _unk0x04[0x0D];
    unsigned char active;                   // 0x11
    char _unk0x12[0x0F];
    bool objectLoaded;                      // 0x21
    char _unk0x22[0x02];
    int unitId;                             // 0x24
    char _unk0x28[0xB8 - 0x28];
    int mode;                               // 0xB8
    char _unk0xBC[0x310 - 0xBC];
    Quest_140368A40* next;                  // 0x310
};
struct QuestList_140368A40 {
    Quest_140368A40* first;
};
struct Game_140368A40 {
    unsigned char reserved[8664];
    QuestList_140368A40* quests;
};
struct Event_140368A40 {
    Game_140368A40* game;
    Unit* unit;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320

// 0x0000000140368A40
void sub_0000000140368A40(Event_140368A40* event)
{
    QuestList_140368A40* list = event->game->quests;
    if (list) {
        for (Quest_140368A40* quest = list->first; quest; quest = quest->next) {
            if (quest->id == 3) {
                quest->objectLoaded = true;
                quest->unitId = !event->unit ? -1 : event->unit->id;
                // Keep the unit id store before reading the quest state.
                _ReadWriteBarrier();
                if (!quest->active)
                    quest->mode = 2;
                sub_000000014027F320(event->unit, quest->mode);
                return;
            }
        }
    }
    if (!event->unit || event->unit->mode != 2)
        sub_000000014027F320(event->unit, 2);
}
