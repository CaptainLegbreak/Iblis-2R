// The life percentage shown for a unit's health bar: 0 when the unit isn't shown (not flagged visible, not in the
// player's view, or the player is in town) and the party info (0x1401160D0) has a value for it, else life * 100
// over the player's own maximum life, or over 0x8000 for any other unit.
struct StatList;
struct StatRecord;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_00000001401160D0(unsigned int nUnitId);   // 0x00000001401160D0
int sub_0000000140256210(Unit*); // 0x140256210

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char gap0C[0x7C];
    StatList* stats;                        // 0x88
    char gap90[0x94];
    unsigned int dwFlags;                   // 0x124
    char gap128[0x95];
    unsigned char tableIndex;               // 0x1BD
};
int sub_0000000140076D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x0000000140076D10
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Level_14016C600
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14016C600
{
    char pad000[0x90];
    Level_14016C600* pLevel;                      // 0x090
};
struct Room_14016C600
{
    char pad000[0x18];
    RoomEx_14016C600* pRoomEx;                    // 0x018
};

static __forceinline bool IsTown_140077F70(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (reinterpret_cast<Room_14016C600*>(pRoom)->pRoomEx->pLevel->nLevelId)
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return true;
        }
    }
    return false;
}

inline int Life_140077F70(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = (StatRecord*)sub_00000001400F94C0(pUnit->tableIndex, 6);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, 6 << 16, pRecord);
}

// 0x0000000140077F70
int sub_0000000140077F70(D2UnitStrc* pUnit)
{
    D2UnitStrc* pPlayer = (D2UnitStrc*)sub_0000000140073B10(g_PlayerIndex);
    const bool bShown = pUnit && (pUnit->dwFlags & 4) && sub_0000000140076D10(pPlayer, pUnit, -1) && !IsTown_140077F70(UNITS_GetRoom(pPlayer));
    const int nParty = sub_00000001401160D0(pUnit ? pUnit->dwUnitId : -1);
    if (!bShown && nParty > 0)
        return 0;
    int nMax = sub_0000000140256210((Unit*)pUnit);
    if (!nMax)
        return 0;
    if (pPlayer != pUnit)
        nMax = 0x8000;
    return Life_140077F70(pUnit) * 100 / nMax;
}
