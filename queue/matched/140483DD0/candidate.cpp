struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x14027EBF0
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int); // 0x14042C5B0

// 0x140483DD0
void sub_0000000140483DD0(D2GameStrc* game, D2UnitStrc* unit)
{
    if (UNITS_GetRoom(unit))
        sub_000000014042C5B0(game, unit, 200);
}
