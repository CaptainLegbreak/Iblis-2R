// Based on Iblis-Codex's UNITS_GetDefense (1.14d 0x006223F0, Source/D2Common/UNITS/Units.cpp); DATATBLS_ApplyRatio
// inline as in verified 0x14042E350. D2R passes the unit's data set to the stat-list and txt getters.
#include "D2Assert.h"

struct D2InventoryStrc;
struct D2StatListStrc;

struct D2UnitStrc
{
    char _unk0x000[0x1BD];
    unsigned char nDataSet;                          // +0x1BD
};

struct D2SkillsTxt
{
    char _unk0x000[0x190];
    unsigned int dwCalc[4];                          // +0x190
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, unsigned short nLayer); // 0x00000001402F5DF0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int sub_0000000140385BE0_FindHandItem(D2InventoryStrc* pInventory, D2UnitStrc** ppItem); // 0x0000000140385BE0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160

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
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x000000014034A0E0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
#line 88 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->nDataSet;
    return 0;
}

// 0x0000000140347B10
int UNITS_GetDefense(D2UnitStrc* pUnit)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    int nDefense = STATLIST_UnitGetStatValue(pUnit, 31, 0);
    nDefense += STATLIST_UnitGetStatValue(pUnit, 2, 0) / 4;
    int nArmorPercent = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 171, 0);
    nArmorPercent += STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 16, 0);

    if (STATES_CheckState(pUnit, 101))
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 101);
        if (pStatList)
        {
            const int nSkillId = STATLIST_GetStatValue(nDataSet, pStatList, 350, 0);
            const int nSkillLevel = STATLIST_GetStatValue(nDataSet, pStatList, 351, 0);
            if (nSkillId > 0 && nSkillLevel > 0)
            {
                const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
                if (pSkillsTxtRecord)
                {
                    D2UnitStrc* pShieldItem = nullptr;
#line 4798 "D2Common\\src\\Units\\Units.cpp"
                    sub_0000000140385BE0_FindHandItem(UNITS_GetInventory(pUnit, __FILE__, __LINE__), &pShieldItem);
                    if (pShieldItem)
                    {
                        nArmorPercent += sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
                    }
                }
            }
        }
    }

    if (nDefense > 0)
    {
        nDefense += nDefense * nArmorPercent / 100;
    }
    else
    {
        nDefense += nDefense * nArmorPercent / -100;
    }

    const int nArmorOverridePercent = STATLIST_UnitGetStatValue(pUnit, 182, 0);
    if (nArmorOverridePercent)
    {
        nDefense += DATATBLS_ApplyRatio(nDefense, nArmorOverridePercent, 100);
    }
    return nDefense;
}
