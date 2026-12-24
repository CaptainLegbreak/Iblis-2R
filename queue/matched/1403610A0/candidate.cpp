// Source/D2Game/Skills/Skills.cpp
// Based on Iblis-Codex SKILLS_ClampVitalsAndUpdateAnimRate (Source/D2Game/SKILLS/Skills.cpp): clamps life, mana and
// stamina to their maxima, then updates the unit's animation rate and velocity.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct Record_1400DD5D0;
struct D2StatListExStrc;
struct D2UnitStrc;

struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListExStrc* stats;          // 0x88
    char unk0x90[0x12D];
    unsigned char tableIndex;                 // 0x1BD
};

int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FA50
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nDataFlag, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(D2StatListExStrc* pStatList, int nLayer_StatId, Record_1400DD5D0* pItemStatCostTxtRecord);   // 0x000000014020BB70
// iblis: differs the same object under the type this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int STATLIST_GetMaxManaFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FAB0
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FB10
void Animation(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140238EB0

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* stats = pUnit->stats;
    if (!stats)
        return 0;
    Record_1400DD5D0* pItemStatCostTxtRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return sub_000000014020BB70(stats, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

// 0x00000001403610A0
void SKILLS_ClampVitalsAndUpdateAnimRate(D2UnitStrc* pUnit)
{
    const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
    if (STATLIST_UnitGetStatValue(pUnit, 6, 0) > nMaxHp)
    {
        STATLIST_SetUnitStat(pUnit, 6, nMaxHp, 0);
    }

    const int nMaxMana = STATLIST_GetMaxManaFromUnit(pUnit);
    if (STATLIST_UnitGetStatValue(pUnit, 8, 0) > nMaxMana)
    {
        STATLIST_SetUnitStat(pUnit, 8, nMaxMana, 0);
    }

    const int nMaxStamina = STATLIST_GetMaxStaminaFromUnit(pUnit);
    if (STATLIST_UnitGetStatValue(pUnit, 10, 0) > nMaxStamina)
    {
        STATLIST_SetUnitStat(pUnit, 10, nMaxStamina, 0);
    }

    Animation(pUnit, "", 0);
}
