// 0x000000014027FE50  Source/D2Client/UI/SkillDesc.cpp
// Adapted from Iblis-Codex's SKILLDESC_GetAttackRateValues (1.14d, Source/D2Client/UI/SkillDesc.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillStrc;
struct D2InventoryStrc;

struct D2SkillsTxt
{
    short nSkillId;                                  // +0x00
};

const D2SkillsTxt* SKILLS_GetSkillsTxtFromSkill(const D2SkillStrc* pSkill);   // 0x000000014033CBC0
int UNITS_GetAttackRate(D2UnitStrc* pAttacker);   // 0x00000001403483C0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit);   // 0x0000000140372C90
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x000000014033D4F0
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
int STATES_CheckStateMaskCurseOnUnit(D2UnitStrc* pUnit);   // 0x0000000140335FD0
int STATES_CheckStateMaskCurableOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336000

// 0x000000014027FE50
void SKILLDESC_GetAttackRateValues(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nSkillId, int nLevel, int* pValue1, int* pValue2)
{
    D2UnitStrc* pItem = nullptr;
    *pValue1 = 0;
    *pValue2 = 0;
    if (!pSkill)
    {
        return;
    }

    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtFromSkill(pSkill);
    if (!pSkillsTxt)
    {
        return;
    }

    *pValue1 = UNITS_GetAttackRate(pUnit);
#line 1336 "D2Client\\src\\UI\\SkillDesc.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (pInventory)
    {
        pItem = INVENTORY_GetLeftHandWeapon(pInventory);
        if (pItem && ITEMS_GetPrimaryType(pItem) == 38)
        {
            *pValue1 = 0;
            *pValue2 = 0;
        }
    }

    int nBonus = 0;
    if (STATES_CheckState(pUnit, 78))
    {
        nBonus = SKILLS_GetWeaponMasteryBonus(pUnit, pItem, pSkill, 0);
    }

    nBonus += STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 119, 0);
    nBonus += SKILLS_GetToHitFactor(pUnit, pSkillsTxt->nSkillId, nLevel);
    *pValue1 += *pValue1 * nBonus / 100;

    *pValue2 = 0;
    if (STATES_CheckStateMaskCurseOnUnit(pUnit))
    {
        *pValue2 = 3;
    }

    if (STATES_CheckStateMaskCurableOnUnit(pUnit))
    {
        *pValue2 = 1;
    }
}
