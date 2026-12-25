struct StatList;
struct StatRecord;
struct D2UnitStrc;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char pad00C[0x88 - 0x0C];
    StatList* pStatList;                    // 0x088
    char pad090[0x124 - 0x90];
    unsigned int flags;                     // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0
struct Level_14006E900
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14006E360
{
    char unk0x000[0x90];
    Level_14006E900* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomEx_14006E360* data;                  // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;                              // 0x04
    int dwUnitId;                           // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    char _unk0x10[0x0C];
    int nLife;                              // 0x1C
    char _unk0x20[0x10];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FA50
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*);   // 0x000000014020BB70

inline bool IsInTown_14006E360(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}
inline bool IsHostile_14006E360(Unit* pPlayer, Unit* pUnit)
{
    if (!pUnit || !(pUnit->flags & 4))
        return false;
    if (!sub_000000014006D0B0(reinterpret_cast<D2UnitStrc*>(pPlayer), reinterpret_cast<D2UnitStrc*>(pUnit), -1))
        return false;
    return !IsInTown_14006E360(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pPlayer)));
}
inline int GetPetLife_14006E360(int nUnitId)
{
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext)
    {
        if (pLink->dwUnitId == nUnitId)
            return pLink->nLife;
    }
    return 0;
}
inline int GetStat_14006E360(Unit* pUnit, int nStat)
{
    if (pUnit && pUnit->pStatList)
    {
        StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
        if (pRecord)
            return GetTotal(pUnit->pStatList, 0x60000, pRecord);
    }
    return 0;
}

// How much life the unit has left, in percent: a pet's as the server sent it, unless it turned on the player.
// 0x000000014006E360
int sub_000000014006E360(Unit* pUnit)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    const bool bHostile = IsHostile_14006E360(pPlayer, pUnit);
    const int nPetLife = GetPetLife_14006E360(!pUnit ? -1 : pUnit->id);
    if (!bHostile && nPetLife > 0)
        return nPetLife;
    int nMaxLife = STATLIST_GetMaxLifeFromUnit(reinterpret_cast<D2UnitStrc*>(pUnit));
    if (!nMaxLife)
        return 0;
    if (pPlayer != pUnit)
        nMaxLife = 0x8000;
    return GetStat_14006E360(pUnit, 6) * 100 / nMaxLife;
}
