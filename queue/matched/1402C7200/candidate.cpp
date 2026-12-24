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
struct Count {
    int levelId;
    int units;
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x140237CA0

// 0x1402C7200
void sub_00000001402C7200(D2GameStrc*, D2UnitStrc* unit, Count* count)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    int levelId = room ? room->data->level->id : 0;
    if (levelId == count->levelId && unit && unit->mode && unit->mode != 17)
        ++count->units;
}
