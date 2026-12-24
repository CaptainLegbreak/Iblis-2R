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
    unsigned char reserved[148];
    D2UnitStrc* unit;
    unsigned char data[624];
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

// 0x1403CDAA0
int sub_00000001403CDAA0(D2GameStrc* game, D2UnitStrc* unit)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    if (!room || room->data->level->id != 38)
        return 0;
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 4)
                goto found;
        }
    }
    return 0;
found:
    quest->unit = unit;
    return 1;
}
