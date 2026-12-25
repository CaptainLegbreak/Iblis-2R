#include "D2Assert.h"

struct D2UnitStrc;
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int UNITS_GetLevelId(D2UnitStrc* pUnit)
{
    return DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
}

// Whether two units stand in the same level.
// 0x0000000140384070
int sub_0000000140384070(D2UnitStrc* pUnit, D2UnitStrc* pOther)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pOther);
    return UNITS_GetLevelId(pUnit) == UNITS_GetLevelId(pOther);
}
