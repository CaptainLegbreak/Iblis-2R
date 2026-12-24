struct D2GameStrc;
struct D2UnitStrc {
    int dwUnitType;
    int classId;
    int id;
    int mode;
};
struct Level {
    unsigned char reserved[504];
    int id;
};
struct RoomData {
    unsigned char reserved[144];
    Level* level;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[24];
    RoomData* data;
};
struct Quest {
    int id;
    unsigned char reserved[40];
    int remaining;
    bool ready;
    bool done;
    unsigned char data[734];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct D2GameStrc {
    unsigned char reserved[8664];
    QuestList* quests;
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x140237CA0

// 0x140343CA0
void sub_0000000140343CA0(D2GameStrc* game, D2UnitStrc* unit)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    if (!room || room->data->level->id != 120)
        return;
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 35)
                goto found;
        }
    }
    quest = nullptr;
found:
    if (!--quest->remaining && quest->ready)
        quest->done = true;
}
