// 0x0000000140474AA0  Source/D2Game/Items/ItemMode.cpp
// D2R-only: puts life, mana and stamina back from a saved record when the maxima still agree, and re-selects the
// saved left and right skills.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

struct D2UnitStatSnapshotStrc
{
    int nLife;                                       // +0x00
    int nMaxLife;                                    // +0x04
    int nMana;                                       // +0x08
    int nMaxMana;                                    // +0x0C
    int nStamina;                                    // +0x10
    int nMaxStamina;                                 // +0x14
    int nRightSkillId;                               // +0x18
    int nLeftSkillId;                                // +0x1C
    int nRightSkillOwnerGUID;                        // +0x20
    int nLeftSkillOwnerGUID;                         // +0x24
};

int sub_00000001402F4D20(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4F20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F7D10
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033DCD0
D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* hUnit);   // 0x000000014034A540
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
bool sub_000000014033A660(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014033A660
void sub_0000000140438A70(D2UnitStrc* pUnit, int bLeft, int nSkillId, int nOwnerGUID);   // 0x0000000140438A70

// 0x0000000140474AA0
void sub_0000000140474AA0_RestoreUnitState(D2UnitStrc* pUnit, const D2UnitStatSnapshotStrc* pSnapshot)
{
    if (sub_00000001402F4D20(pUnit) == pSnapshot->nMaxLife)
    {
        const int nLife = pSnapshot->nLife;
        if (STATLIST_UnitGetStatValue(pUnit, 6, 0) != nLife)
        {
            STATLIST_SetUnitStat(pUnit, 6, nLife, 0);
        }
    }

    if (sub_00000001402F4E20(pUnit) == pSnapshot->nMaxMana)
    {
        const int nMana = pSnapshot->nMana;
        if (STATLIST_UnitGetStatValue(pUnit, 8, 0) != nMana)
        {
            STATLIST_SetUnitStat(pUnit, 8, nMana, 0);
        }
    }

    if (STATLIST_GetMaxStaminaFromUnit(pUnit) == pSnapshot->nMaxStamina)
    {
        const int nStamina = pSnapshot->nStamina;
        if (STATLIST_UnitGetStatValue(pUnit, 10, 0) != nStamina)
        {
            STATLIST_SetUnitStat(pUnit, 10, nStamina, 0);
        }
    }

    if (pSnapshot->nLeftSkillId)
    {
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, pSnapshot->nLeftSkillId, pSnapshot->nLeftSkillOwnerGUID);
        if (pSkill && pSkill != UNITS_GetLeftSkill(pUnit) && sub_000000014033A660(pUnit, pSkill))
        {
            sub_0000000140438A70(pUnit, 1, pSnapshot->nLeftSkillId, pSnapshot->nLeftSkillOwnerGUID);
        }
    }

    if (pSnapshot->nRightSkillId)
    {
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, pSnapshot->nRightSkillId, pSnapshot->nRightSkillOwnerGUID);
        if (pSkill && pSkill != UNITS_GetRightSkill(pUnit) && sub_000000014033A660(pUnit, pSkill))
        {
            sub_0000000140438A70(pUnit, 0, pSnapshot->nRightSkillId, pSnapshot->nRightSkillOwnerGUID);
        }
    }
}
