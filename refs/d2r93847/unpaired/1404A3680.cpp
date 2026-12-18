struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
void AITACTICS_Idle(D2GameStrc*,D2UnitStrc*,int); // 0x00000001404A6D10
// 0x00000001404A3680
void AITHINK_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (UNITS_GetRoom(pUnit))
        AITACTICS_Idle(pGame, pUnit, 200);
}
