// 0x0000000140439070  Source/D2Game/Skills/Skills.cpp
// Based on Iblis-Codex SKILLS_ClampVitalsAndUpdateAnimRate (Source/D2Game/SKILLS/Skills.cpp): clamps life, mana and
// stamina to their maxima, then updates the unit's animation rate and velocity.
struct D2UnitStrc;

int sub_00000001402F4D20(D2UnitStrc* pUnit); // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
int sub_00000001402F4F20(D2UnitStrc* pUnit);   // 0x00000001402F4F20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);                   // 0x0000000140350B40

// 0x0000000140439070
void SKILLS_ClampVitalsAndUpdateAnimRate(D2UnitStrc* pUnit)
{
    const int nMaxHp = sub_00000001402F4D20(pUnit);
    if (STATLIST_UnitGetStatValue(pUnit, 6, 0) > nMaxHp)
    {
        STATLIST_SetUnitStat(pUnit, 6, nMaxHp, 0);
    }

    const int nMaxMana = sub_00000001402F4E20(pUnit);
    if (STATLIST_UnitGetStatValue(pUnit, 8, 0) > nMaxMana)
    {
        STATLIST_SetUnitStat(pUnit, 8, nMaxMana, 0);
    }

    const int nMaxStamina = sub_00000001402F4F20(pUnit);
    if (STATLIST_UnitGetStatValue(pUnit, 10, 0) > nMaxStamina)
    {
        STATLIST_SetUnitStat(pUnit, 10, nMaxStamina, 0);
    }

#line 308 "D2Game\\src\\Skills\\Skills.cpp"
    sub_0000000140350B40(pUnit, __FILE__, __LINE__);
}
