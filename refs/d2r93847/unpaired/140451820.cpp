// 0x0000000140451820  SUNITDMG_AddLeechedLife (Iblis-Codex SUnitDmg.cpp): adds leeched life up to the maximum and
// returns what was added. D2R sets the stat in each branch.
// iblis: std:c++17

struct D2UnitStrc;

int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10

// 0x0000000140451820
int SUNITDMG_AddLeechedLife(D2UnitStrc* pUnit, int nLifeLeeched)
{
    if (nLifeLeeched <= 0)
    {
        return 0;
    }

    if (sub_000000014034C2C0(pUnit))
    {
        return 0;
    }

    if (STATES_CheckState(pUnit, 92))
    {
        return 0;
    }

    const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
    const int nHp = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    if (nHp + nLifeLeeched < nMaxHp)
    {
        STATLIST_SetUnitStat(pUnit, 6, nHp + nLifeLeeched, 0);
        return nLifeLeeched;
    }

    STATLIST_SetUnitStat(pUnit, 6, nMaxHp, 0);
    return nMaxHp - nHp;
}
