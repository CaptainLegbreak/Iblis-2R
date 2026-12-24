struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x140237CA0
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int); // 0x1403D47E0

// 0x1403F5A90
void sub_00000001403F5A90(D2GameStrc* game, D2UnitStrc* unit)
{
    if (UNITS_GetRoom(unit))
        sub_00000001403D47E0(game, unit, 200);
}
