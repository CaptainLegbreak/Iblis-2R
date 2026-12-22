struct Unit {
    int type;
    int classId;
    int id;
};
struct Quest {
    int id;
    unsigned char reserved[13];
    bool active;
    unsigned char data[15];
    bool initialized;
    unsigned char padding[2];
    int unitId;
    int extra;
    int mode;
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
struct Level {
    unsigned char reserved[504];
    int id;
};
struct RoomData {
    unsigned char reserved[144];
    Level* level;
};
struct Room {
    unsigned char reserved[24];
    RoomData* data;
};
struct Event {
    Game* game;
    Unit* unit;
    Room* room;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320

// 0x1404405E0
void sub_00000001404405E0(Event* event)
{
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 20)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (event->room && event->room->data->level->id == 104) {
        sub_000000014027F320(event->unit, 2);
        return;
    }
    if (quest) {
        quest->initialized = true;
        quest->unitId = !event->unit ? -1 : event->unit->id;
        sub_000000014027F320(event->unit, quest->mode);
    }
}
