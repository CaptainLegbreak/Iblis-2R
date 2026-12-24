struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct PlayerData_1400DA300
{
    char pad0[0x1CC];
    int nMode;                              // 0x1CC
    int nFirst;                             // 0x1D0
    int nSecond;                            // 0x1D4
};

struct UnitView_1400DA300
{
    int nType;                              // 0x00
    char pad4[0xC];
    PlayerData_1400DA300* pData;            // 0x10
};

inline int IsAt(UnitView_1400DA300* pUnit, int nFirst, int nSecond)
{
    PlayerData_1400DA300* pData = pUnit->pData;
    int nValue = pData->nSecond;
    return pData->nFirst == nFirst && nValue == nSecond;
}

// Whether the local player (a player unit) is in one of modes 19, 22, 43, 47, 64 or 65 with the given pair of values.
// 0x00000001400DA300
int sub_00000001400DA300(int nFirst, int nSecond)
{
    UnitView_1400DA300* pUnit = (UnitView_1400DA300*)sub_000000014006B290(g_PlayerIndex);
    if (!pUnit || pUnit->nType != 0 || !pUnit->pData)
        return 0;
    switch (pUnit->pData->nMode)
    {
    case 19:
    case 22:
    case 43:
    case 47:
    case 64:
    case 65:
        return IsAt(pUnit, nFirst, nSecond);
        break;
    }
    return 0;
}
