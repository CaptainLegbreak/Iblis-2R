struct D2UnitStrc {
    unsigned char reserved[0x124];
    unsigned dwFlagEx;
    unsigned char padding[0x28];
    D2UnitStrc* nextUpdate;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[0x30];
    D2UnitStrc* updateHead;
    unsigned char padding[0x10];
    int* dirty;
    unsigned char tail[4];
    unsigned flags;
};
#include "D2Assert.h"
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0

// 0x1402AA2B0
void sub_00000001402AA2B0(D2UnitStrc* unit)
{
    D2_ASSERT(unit);
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    if (!room || (room->flags & 4) || (unit->dwFlagEx & 0x2000)) return;
    unit->dwFlagEx |= 0x2000;
    *room->dirty = 1;
    D2UnitStrc** head = &room->updateHead;
    D2_ASSERT(head);
    unit->nextUpdate = *head;
    *head = unit;
}

