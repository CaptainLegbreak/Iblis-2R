// 0x00000001405839A0  Source/D2Game/Skills/SkillItem.cpp
// Based on Iblis-Codex SKILLITEM_EventFunc18_HealAfterDemonKill (Source/D2Game/SKILLS/SkillItem.cpp): killing a demon
// heals the attacker by the item stat (life in 1/256ths, clamped to its maximum) and shows overlay 151.
struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;

int MONSTERS_IsDemon(D2UnitStrc* pMonster);   // 0x00000001403AF190
int sub_00000001402F5C60(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
int sub_00000001402F4D20(D2UnitStrc* pUnit); // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F7D10
// iblis: differs the other callers declare the layer unsigned short; here an int layer gives the original argument order (xor r9d after the clamp)
void UNITS_SetOverlay(D2UnitStrc* pTarget, int nOverlay, int nArg); // 0x0000000140349020

// 0x00000001405839A0
int SKILLITEM_EventFunc18_HealAfterDemonKill(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pAttacker || !pUnit || !MONSTERS_IsDemon(pUnit))
    {
        return 0;
    }

    const int nValue = sub_00000001402F5C60(pAttacker, (unsigned int)nSkillId >> 16, nSkillId);
    if (!nValue)
    {
        return 0;
    }

    const int nMaxHp = sub_00000001402F4D20(pAttacker);
    int nHitpoints = STATLIST_UnitGetStatValue(pAttacker, 6, 0);
    if (nHitpoints >= nMaxHp)
    {
        return 0;
    }

    nHitpoints += nValue << 8;
    nHitpoints = nHitpoints > 0 ? nHitpoints : 0;
    STATLIST_SetUnitStat(pAttacker, 6, nHitpoints < nMaxHp ? nHitpoints : nMaxHp, 0);
    UNITS_SetOverlay(pAttacker, 151, 0);
    return 1;
}
