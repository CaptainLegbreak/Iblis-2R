// Whether a unit of the given type and class is in the rooms around the local player.

struct D2UnitStrc;
struct D2ActiveRoomStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0

// 0x0000000140248DA0
int sub_0000000140248DA0(int nUnitType, int nClassId)
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    return UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(pPlayer), nUnitType, nClassId) != nullptr;
}
