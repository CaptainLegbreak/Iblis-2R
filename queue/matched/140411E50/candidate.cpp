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

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
void sub_0000000140376200(Game*, D2UnitStrc*, D2UnitStrc*); // 0x140376200

// 0x140411E50
void OBJECTS_VisitRoomTiles(ObjectOperation* operation)
{
    D2ActiveRoomStrc* room = UNITS_GetRoom(operation->unit);
    D2_ASSERT(room);
    for (D2UnitStrc* unit = room->pUnitFirst; unit; unit = unit->pRoomNext) {
        if (unit->dwUnitType == 5)
            sub_0000000140376200(operation->game, operation->player, unit);
    }
}

