struct D2UnitStrc;
struct D2ActiveRoomStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440

// 0x000000014009A180
D2ActiveRoomStrc* sub_000000014009A180()
{
    D2UnitStrc* pUnit = sub_000000014009A480(sub_000000014008B2D0());
    if (pUnit)
    {
        return UNITS_GetRoom(pUnit);
    }

    return nullptr;
}
