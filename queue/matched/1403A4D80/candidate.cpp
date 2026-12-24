struct D2GameStrc;
struct D2UnitStrc;
struct RoomData {
    unsigned char reserved[80];
    unsigned int flags;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[24];
    RoomData* data;
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x140237CA0

// 0x1403A4D80
int sub_00000001403A4D80(D2GameStrc*, D2UnitStrc* unit, void* context)
{
    if (!context) {
        D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
        if (room)
            room->data->flags &= ~(1u << 22);
    }
    return 0;
}
