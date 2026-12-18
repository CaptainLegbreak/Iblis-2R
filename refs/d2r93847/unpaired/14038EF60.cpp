// 0x000000014038EF60  Source/D2Common/Units/UnitRoom.cpp
// Based on Iblis-Codex UNITROOM_IsUnitInRoom (1.14d 0x0064C260, Source/D2Common/UNITS/UnitRoom.cpp): whether the unit is
// in the room's unit list.
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2UnitStrc
{
    char _unk0x000[0x160];
    D2UnitStrc* ptRoomNext;                          // +0x160
};

D2UnitStrc** DUNGEON_GetUnitListFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402E8070

// 0x000000014038EF60
int UNITROOM_IsUnitInRoom(D2ActiveRoomStrc* pRoom, D2UnitStrc* hUnit)
{
#line 354 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(hUnit);
#line 357 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(hUnit);

    if (!pRoom)
    {
        return 0;
    }

    D2UnitStrc* pRoomUnit = *DUNGEON_GetUnitListFromRoom(pRoom);
    while (pRoomUnit != hUnit)
    {
        pRoomUnit = pRoomUnit->ptRoomNext;
        if (!pRoomUnit)
        {
            return 0;
        }
    }

    return 1;
}
