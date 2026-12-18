// 0x000000014033AF30  SKILLS_CalculateKickDamage
// Adapted from Iblis-Codex SKILLS_CalculateKickDamage (1.14d 0x00646280, Source/D2Common/SKILLS/Skills.cpp) and
// D2MOO (MIT). D2R asserts the unit, reads the inventory through UNITS_GetInventory and passes the data-table set to
// the items record getter; DATATBLS_ApplyRatio is inlined (form of queue/matched/14042E350).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

struct D2ItemsTxt
{
    char _unk0x000[0x10F];
    unsigned char nMinDam;                           // +0x10F
    unsigned char nMaxDam;                           // +0x110
};

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
unsigned char sub_000000014036CA10(D2UnitStrc* pItem);   // 0x000000014036CA10
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int ITEMS_CanBeEquipped(D2UnitStrc* pItem);   // 0x000000014036AD20
D2UnitStrc* sub_00000001402F8120(D2UnitStrc* pItem, int nArg);   // 0x00000001402F8120
void sub_00000001402F81A0(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bType);   // 0x00000001402F81A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
unsigned short sub_00000001403736E0_GetItemsTxtValue(D2UnitStrc* pItem);   // 0x00000001403736E0
unsigned short sub_0000000140373490_GetItemsTxtValue(D2UnitStrc* pItem);   // 0x0000000140373490

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(nMultiplier * nValue) / nDivisor;
}

// 0x000000014033AF30
void SKILLS_CalculateKickDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pDamagePercent)
{
#line 4866 "D2Common\\src\\Skills\\Skills.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
    {
        return;
    }

    const int nKickDamage = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 137, 0);
    *pMinDamage += nKickDamage;
    *pMaxDamage += nKickDamage;

#line 4875 "D2Common\\src\\Skills\\Skills.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (!pInventory)
    {
        return;
    }

    int nValue;
    D2UnitStrc* pLeftHand = INVENTORY_GetLeftHandWeapon(pInventory);
    D2UnitStrc* pOtherHand = nullptr;
    if (pLeftHand)
    {
        nValue = sub_000000014036CA10(pLeftHand);
        pOtherHand = INVENTORY_GetItemFromBodyLoc(pInventory, (nValue == 4) + 4);
    }

    if (ITEMS_CheckItemTypeId(pLeftHand, 0x2D) && ITEMS_CanBeEquipped(pLeftHand) && sub_00000001402F8120(pLeftHand, 0))
    {
        sub_00000001402F81A0(pUnit, pLeftHand, 0);
    }
    else
    {
        pLeftHand = nullptr;
    }

    if (pOtherHand && pOtherHand != pLeftHand && ITEMS_CheckItemTypeId(pOtherHand, 0x2D) && ITEMS_CanBeEquipped(pOtherHand) && sub_00000001402F8120(pOtherHand, 0))
    {
        sub_00000001402F81A0(pUnit, pOtherHand, 0);
    }

    D2UnitStrc* pBoots = INVENTORY_GetItemFromBodyLoc(pInventory, 9);
    if (pBoots && UNITS_GetUnitType(pBoots) == 4)
    {
#line 4912 "D2Common\\src\\Skills\\Skills.cpp"
        const int nClassId = UNITS_GetUnitClassId(pBoots, __FILE__, __LINE__);
        const unsigned char nDataSet = UNITS_GetDataSet(pBoots);
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, nClassId);
        if (pItemsTxtRecord)
        {
            int nMin = nKickDamage + pItemsTxtRecord->nMinDam;
            int nMax = nKickDamage + pItemsTxtRecord->nMaxDam;
            int nBonus = 0;
            nValue = static_cast<short>(sub_00000001403736E0_GetItemsTxtValue(pBoots));
            if (nValue)
            {
                nBonus += DATATBLS_ApplyRatio(STATLIST_UnitGetStatValue(pUnit, 0, 0), nValue, 100);
            }

            nValue = static_cast<short>(sub_0000000140373490_GetItemsTxtValue(pBoots));
            if (nValue)
            {
                nBonus += DATATBLS_ApplyRatio(STATLIST_UnitGetStatValue(pUnit, 2, 0), nValue, 100);
            }

            nBonus += STATLIST_UnitGetStatValue(pUnit, 25, 0);
            const int nPercent = STATLIST_UnitGetStatValue(pUnit, 17, 0);
            if (nMin >= nMax)
            {
                nMax = nMin;
            }

            *pDamagePercent += (nBonus > -90 ? nBonus : -90) + nPercent;
            *pMinDamage += nMin;
            *pMaxDamage += nMax;
        }
    }

    if (pLeftHand)
    {
        sub_00000001402F81A0(pUnit, pLeftHand, 1);
    }
}
