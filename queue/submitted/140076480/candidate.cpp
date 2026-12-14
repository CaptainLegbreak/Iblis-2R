// Brings the unit's path up to date (0x1400CA380), then returns the room its path is in.
#include "D2Assert.h"

struct Room_140076480;

struct Path_140076480
{
    char pad00[0x70];
    Room_140076480* pRoom;      // 0x70
};

struct Unit_140076480
{
    int nType;                  // 0x00
    char pad04[0x34];
    Path_140076480* pPath;      // 0x38
};

void sub_00000001400CA380(Unit_140076480* pUnit);   // 0x00000001400CA380

// 0x0000000140076480
Room_140076480* sub_0000000140076480(Unit_140076480* pUnit)
{
    sub_00000001400CA380(pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    D2_ASSERT(pUnit->pPath);
    return pUnit->pPath->pRoom;
}
