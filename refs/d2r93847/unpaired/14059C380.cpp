#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc*); // 0x00000001402EFC10

// 0x000000014059C380
int sub_000000014059C380(D2UnitStrc* first, D2UnitStrc* second)
{
#line 382 "D2Game\\src\\Ai\\AiColossal.cpp"
    D2_ASSERT(first);
#line 383 "D2Game\\src\\Ai\\AiColossal.cpp"
    D2_ASSERT(second);
    const int level = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(first));
    return level == DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(second));
}
