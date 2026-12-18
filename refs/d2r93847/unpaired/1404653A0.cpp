// 0x00000001404653A0  Source/D2Game/Missiles/MissMode.cpp
// Based on Iblis-Codex MISSMODE_ApplyDamageFlagsAndTargetAc (Source/D2Game/MISSILES/MissMode.cpp): sets the damage
// flags, then lowers a non-hireling monster's armor by the missile's target-AC stat (never below 0). D2R does not
// null-check the unit.
struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;

void sub_0000000140462E40(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x0000000140462E40
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pHireling);   // 0x00000001403AF240
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10

// 0x00000001404653A0
void MISSMODE_ApplyDamageFlagsAndTargetAc(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    sub_0000000140462E40(pGame, pMissile, pUnit, pDamage);
    if (UNITS_GetUnitType(pUnit) == 1 && !MONSTERS_GetHirelingAct(pUnit))
    {
        const int nDamageTargetAc = STATLIST_UnitGetStatValue(pMissile, 0x78, 0);
        if (nDamageTargetAc)
        {
            int nArmor = nDamageTargetAc + STATLIST_UnitGetStatValue(pUnit, 0x1F, 0);
            if (nArmor < 0)
                nArmor = 0;
            STATLIST_SetUnitStat(pUnit, 0x1F, nArmor, 0);
        }
    }
}
