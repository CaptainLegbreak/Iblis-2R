struct State_1403E13D0
{
    int aUnk00[11];
    int nW;                             // 0x2C
    int aRest[4];
};

struct Link_1403E13D0
{
    char _unk00[0x38];
    unsigned short wFlags;              // 0x38
};

struct MonsterData_1403E13D0
{
    char _unk00[0x38];
    Link_1403E13D0* pLink;              // 0x38
    char _unk40[0x38];
    State_1403E13D0 tState;              // 0x78
};

struct Unit_1403E13D0
{
    int nUnitType;                      // 0x00
    char _unk04[0x0C];
    MonsterData_1403E13D0* pMonsterData;    // 0x10
};

struct D2UnitStrc;
struct Unit;
void sub_00000001403E1250(D2UnitStrc* pUnit, int nValue);   // 0x00000001403E1250
void sub_00000001403E12D0(Unit_1403E13D0* pUnit, int nValue);   // 0x00000001403E12D0
int STATLIST_GetUnitAlignment(Unit* pUnit);   // 0x000000014020F240

static __forceinline MonsterData_1403E13D0* GetMonsterData(Unit_1403E13D0* pUnit)
{
    if (pUnit && pUnit->nUnitType == 1)
        return pUnit->pMonsterData;
    return 0;
}

// Refreshes a monster with its state's last value, applies nValue, then flags its link (bit 8) unless the kind check gives 2.
// 0x00000001403E13D0
void sub_00000001403E13D0(Unit_1403E13D0* pUnit, int nValue)
{
    MonsterData_1403E13D0* pData = GetMonsterData(pUnit);
    if (pData)
    {
        State_1403E13D0 tState = pData->tState;
        sub_00000001403E1250(reinterpret_cast<D2UnitStrc*>(pUnit), tState.nW);
    }
    sub_00000001403E12D0(pUnit, nValue);
    if (pUnit && pUnit->nUnitType == 1 && STATLIST_GetUnitAlignment(reinterpret_cast<Unit*>(pUnit)) != 2)
    {
        pData = GetMonsterData(pUnit);
        if (pData && pData->pLink)
            pData->pLink->wFlags |= 8;
    }
}
