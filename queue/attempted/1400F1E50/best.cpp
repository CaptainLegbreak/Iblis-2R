struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct PlayerData_1400F1E50
{
    char pad0[0x1CC];
    int nMode;                              // 0x1CC
    int nFirst;                             // 0x1D0
    int nSecond;                            // 0x1D4
};

struct UnitView_1400F1E50
{
    int nType;                              // 0x00
    char pad4[0xC];
    PlayerData_1400F1E50* pData;            // 0x10
};

inline int IsAt(UnitView_1400F1E50* pUnit, int nFirst, int nSecond)
{
    PlayerData_1400F1E50* pData = pUnit->pData;
    int nValue = pData->nSecond;
    return pData->nFirst == nFirst && nValue == nSecond;
}

// Whether the local player (a player unit) is in one of modes 19, 22, 43, 47, 64 or 65 with the given pair of values.
// 0x00000001400F1E50
int sub_00000001400F1E50(int nFirst, int nSecond)
{
    UnitView_1400F1E50* pUnit = (UnitView_1400F1E50*)sub_0000000140073B10(g_PlayerIndex);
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
