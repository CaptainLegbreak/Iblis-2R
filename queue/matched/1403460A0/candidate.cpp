struct D2UnitStrc {
    int type;
    int classId;
    int id;
    int mode;
};
struct Level {
    unsigned char reserved[504];
    int id;
};
struct Room {
    unsigned char reserved[144];
    Level* level;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[24];
    Room* data;
};
struct Quest {
    int id;
    unsigned char reserved[162];
    bool warpEnabled;
    unsigned char tail[617];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct ObjectOperation {
    Game* game;
    D2UnitStrc* unit;
    D2UnitStrc* player;
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
void sub_00000001402EDC10(Game*, D2UnitStrc*, int, int); // 0x1402EDC10

// 0x1403460A0
int sub_00000001403460A0(ObjectOperation* event)
{
    if (!event->unit || event->unit->mode != 2)
        return 0;
    QuestList* list = event->game->quests;
    Quest* quest;
    if (list) {
        for (quest = list->first; quest; quest = quest->next) {
            if (quest->id == 36)
                goto found;
        }
    }
    quest = nullptr;
found:
    D2ActiveRoomStrc* room = UNITS_GetRoom(event->player);
    if (!room || room->data->level->id != 131 || !quest->warpEnabled)
        return 0;
    sub_00000001402EDC10(event->game, event->player, 132, 11);
    return 1;
}
