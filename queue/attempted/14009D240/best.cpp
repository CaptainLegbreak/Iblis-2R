struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwAnimMode;                // 0x0C
    char unk0x10[0x124 - 0x10];
    unsigned int dwFlagEx;                  // 0x124
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_0000000140076D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x0000000140076D10
int sub_00000001401160D0(unsigned int nUnitId);   // 0x00000001401160D0
int sub_0000000140077F70(D2UnitStrc* pUnit);   // 0x0000000140077F70

static inline bool IsTown_14009D240(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

template <class T> inline const T& Max_14009D240(const T& a, const T& b) { return a < b ? b : a; }
template <class T> inline const T& Min_14009D240(const T& a, const T& b) { return b < a ? b : a; }

// For a live monster (not flagged 0x10000): nValue scaled by a percentage, at least nMin and at most nValue. The
// percentage is 0x1401160D0's when positive, except for a pet of the local player while the player is out of town;
// otherwise 0x140077F70's.
// 0x000000014009D240
int sub_000000014009D240(D2UnitStrc* pUnit, int nValue, int nMin)
{
    if (!pUnit || pUnit->dwUnitType != 1 || (pUnit->dwFlagEx & 0x10000) || pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12)
        return 0;
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    bool bAway = false;
    if ((pUnit->dwFlagEx & 4) && sub_0000000140076D10(pPlayer, pUnit, -1))
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (!pRoom || !IsTown_14009D240(pRoom->data->level->id))
            bAway = true;
    }
    int nPercent = sub_00000001401160D0(pUnit->dwUnitId);
    if (bAway || nPercent <= 0)
        nPercent = sub_0000000140077F70(pUnit);
    return Min_14009D240(nValue, Max_14009D240(nMin, nPercent * nValue / 100));
}
