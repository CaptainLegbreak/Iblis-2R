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
struct Quest_14031D650 {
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
    Quest_14031D650* next;                  // 0x310
};
struct QuestList_14031D650 {
    Quest_14031D650* first;
};
struct Game_14031D650 {
    unsigned char reserved[8664];
    QuestList_14031D650* quests;
};
struct Event_14031D650 {
    Game_14031D650* game;
    Unit* unit;
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x000000014031D650
void sub_000000014031D650(Event_14031D650* event)
{
    QuestList_14031D650* list = event->game->quests;
    if (list) {
        for (Quest_14031D650* quest = list->first; quest; quest = quest->next) {
            if (quest->id == 3) {
                quest->objectLoaded = true;
                quest->unitId = !event->unit ? -1 : event->unit->id;
                // Keep the unit id store before reading the quest state.
                _ReadWriteBarrier();
                if (!quest->active)
                    quest->mode = 2;
                UNITS_ChangeAnimMode(event->unit, quest->mode);
                return;
            }
        }
    }
    if (!event->unit || event->unit->mode != 2)
        UNITS_ChangeAnimMode(event->unit, 2);
}
