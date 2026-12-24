// Brings the unit's path up to date (0x1400B2DC0), then returns the room its path is in.
#include "D2Assert.h"

struct Room_14006C8A0;

struct Path_14006C8A0
{
    char pad00[0x70];
    Room_14006C8A0* pRoom;      // 0x70
};

struct Unit_14006C8A0
{
    int nType;                  // 0x00
    char pad04[0x34];
    Path_14006C8A0* pPath;      // 0x38
};

void sub_00000001400B2DC0(Unit_14006C8A0* pUnit);   // 0x00000001400B2DC0

// 0x000000014006C8A0
Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit)
{
    sub_00000001400B2DC0(pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    D2_ASSERT(pUnit->pPath);
    return pUnit->pPath->pRoom;
}
