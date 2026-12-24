#include "D2Assert.h"

struct Game;
struct D2UnitStrc {
    int dwUnitType;
    unsigned char reserved[348];
    D2UnitStrc* pRoomNext;
};

struct D2ActiveRoomStrc {
    unsigned char reserved[168];
    D2UnitStrc* pUnitFirst;
};

struct ObjectOperation {
    Game* game;
    D2UnitStrc* unit;
    D2UnitStrc* player;
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
void sub_000000014032ACD0(Game*, D2UnitStrc*, D2UnitStrc*); // 0x14032ACD0

// 0x1403B9A70
void OBJECTS_VisitRoomTiles(ObjectOperation* operation)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(operation->unit);
    D2_ASSERT(room);
    for (D2UnitStrc* unit = room->pUnitFirst; unit; unit = unit->pRoomNext) {
        if (unit->dwUnitType == 5)
            sub_000000014032ACD0(operation->game, operation->player, unit);
    }
}

