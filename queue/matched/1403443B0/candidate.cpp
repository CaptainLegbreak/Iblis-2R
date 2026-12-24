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
    unsigned char reserved[112];
    int count;
    unsigned char data[664];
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

// 0x1403443B0
int sub_00000001403443B0(D2GameStrc* game, D2UnitStrc* unit)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    if (!room || room->data->level->id != 120 || !unit || !unit->mode || unit->mode == 17)
        return 0;
    Quest* quest;
    if (game->quests) {
        for (quest = game->quests->first; quest; quest = quest->next) {
            if (quest->id == 35)
                goto found;
        }
    }
    quest = nullptr;
found:
    ++quest->count;
    return 0;
}
