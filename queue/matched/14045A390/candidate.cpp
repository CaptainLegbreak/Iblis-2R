struct D2GameStrc;
struct D2LevelStrc
{
    char p00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char p00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2RoomExStrc* data;                     // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char p10[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
bool sub_0000000140284120(D2UnitStrc* pUnit, bool bFlag2, bool bFlag3, bool bFlag4, bool bFlag5);   // 0x0000000140284120
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10

inline int IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}
inline int IsInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}

// Whether the attract curse can turn others on this unit: alive, outside a town, a real monster and an enemy.
// 0x000000014045A390
int sub_000000014045A390(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    return pTarget && !STATLIST_GetUnitAlignment(pTarget) && sub_0000000140284120(pTarget, true, true, true, true)
        && !IsDead(pTarget) && !IsInTown(UNITS_GetRoom(pTarget)) && sub_0000000140379B10(pGame, pUnit, pTarget, true);
}
