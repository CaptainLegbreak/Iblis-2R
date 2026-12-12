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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x14027EBF0

// 0x1403750B0
void sub_00000001403750B0(D2GameStrc*, D2UnitStrc* unit, Count* count)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    if (room && count->levelId == room->data->level->id)
        ++count->units;
}
