// The level id of the room the local player stands in; 0 without a player or a room.

struct D2UnitStrc;
struct D2ActiveRoomStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10

// 0x00000001400D8FF0
int sub_00000001400D8FF0()
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom)
        {
            return DUNGEON_GetLevelIdFromRoom(pRoom);
        }
    }

    return 0;
}
