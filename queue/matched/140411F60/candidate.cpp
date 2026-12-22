extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Unit {
    int type;
    int classId;
    int id;
};
struct Quest {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char padding[19];
    bool objectLoaded13;
    unsigned char data[18];
    int objectMode13;
    unsigned char extra[16];
    int objectId13;
    unsigned char tail[704];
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

// 0x140411F60
void sub_0000000140411F60(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 13)
                goto found;
        }
    }
    return;
found:
    quest->objectLoaded13 = true;
    quest->objectId13 = !event->unit ? -1 : event->unit->id;
    // Publish the object ID before checking quest activity.
    int mode = 2;
    _ReadWriteBarrier();
    Unit* target = event->unit;
    if (quest->active)
        mode = static_cast<volatile Quest*>(quest)->objectMode13;
    UNITS_ChangeAnimMode(target, mode);
}
