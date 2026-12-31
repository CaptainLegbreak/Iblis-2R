// SKILLDESC_DrawElementalArrowDamageLine
// Skill description: the weapon damage the skill uses, plus three calculated shares of the unit's own damage, each raised by
// its element's bonus. Follows the Debug build's 0x140856110.
#include <cstring>
#include "D2Assert.h"

struct D2SkillStrc;
struct Unit;
struct StatRecord;
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x80];
    D2StatListStrc* stats;            // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatList;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
struct UNIT;
struct Unit;
struct Inventory;
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C8060
{
    short nSkillId;                         // 0x00
    char unk0x02[0x190 - 0x02];
    int dwCalc[4];                          // 0x190
    char unk0x1A0[0x24C - 0x1A0];
    unsigned char nHitShift;                // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
Unit* PLAYER_GetWeaponForSkill(Unit* pUnit);   // 0x000000014023B720
int sub_0000000140241B30(Unit* pUnit, Inventory* pInventory, unsigned char nArg3);   // 0x0000000140241B30

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nValue * nMultiplier / nDivisor;
}

inline int SKILLDESC_GetETypeColor(int nEType)
{
    switch (nEType)
    {
    case 1:
        return 1;
    case 2:
        return 9;
    case 4:
        return 3;
    case 3:
        return 3;
    case 5:
        return 2;
    default:
        return 0;
    }
}

inline void SKILLDESC_GetFullWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem)
{
    SKILLDESC_GetWeaponDamage(pUnit, pMinDamage, pMaxDamage, pColor, nArg5, nArg6, pSkill, nRatio, pItem);
    SKILLDESC_GetElementalDamage(pUnit, pMinDamage, pMaxDamage, pColor, 0, pSkill);
}

inline void SKILLDESC_AddWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nSrcDam, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    if (nSrcDam != 0)
    {
        int nMin = 0;
        int nMax = 0;
        SKILLDESC_GetFullWeaponDamage(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 128, pItem);
        *pMinDamage += nMin * nSrcDam / 128;
        *pMaxDamage += nMax * nSrcDam / 128;
    }
}

#define D2MAX(a, b) ((a) > (b) ? (a) : (b))

inline void SKILLDESC_FormatDamageRange(int nMin, int nMax, char* pBuffer)
{
    if (nMin >= nMax)
        nMax = nMin + 1;
    sub_00000001401C0B90(pBuffer, nMin, nMax);
}

inline void STRING_Assign(String_1400357E0* pString, const char* pText)
{
    pString->assign(pText, *pText ? strlen(pText) : 0);
}

// 0x00000001401C8060
void SKILLDESC_DrawElementalArrowDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C8060* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, int nUnused, int* pColor)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;

    int nMin = 0;
    int nMax = 0;
    const int nSrcDam = pSkillsTxtRecord->nSrcDam;
    *pColor = SKILLDESC_GetETypeColor(pSkillsTxtRecord->nEType);
    SKILLDESC_AddWeaponDamage(pUnit, &nMin, &nMax, pColor, nSrcDam, pSkill, nullptr);
    int nBaseMin = 0;
    int nBaseMax = 0;
    if (PLAYER_GetWeaponForSkill(reinterpret_cast<Unit*>(pUnit)))
    {
        const unsigned char nHand = 0;
        if (sub_0000000140241B30(reinterpret_cast<Unit*>(pUnit), static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit*>(pUnit))), nHand) == 2)
        {
            nBaseMin = STATLIST_UnitGetStatValue(pUnit, 23, 0);
            nBaseMax = STATLIST_UnitGetStatValue(pUnit, 24, 0);
        }
        else
        {
            nBaseMin = STATLIST_UnitGetStatValue(pUnit, 21, 0);
            nBaseMax = STATLIST_UnitGetStatValue(pUnit, 22, 0);
        }
    }
    else
    {
        nBaseMin = STATLIST_UnitGetStatValue(pUnit, 21, 0);
        nBaseMax = STATLIST_UnitGetStatValue(pUnit, 22, 0);
    }
    const int nAddMin = STATLIST_UnitGetStatValue(pUnit, 185, 0);
    const int nAddMax = STATLIST_UnitGetStatValue(pUnit, 186, 0);
    nBaseMin += nAddMin;
    nBaseMax += nAddMax;
    nBaseMin = D2MAX(nBaseMin, 1);
    nBaseMax = D2MAX(nBaseMax, 2);
    if (nBaseMax < nBaseMin)
        nBaseMax = nBaseMin;
    const int nSkillId = pSkillsTxtRecord->nSkillId;
    int nPercent0 = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nPercent0)
    {
        const int nBonus = STATLIST_UnitGetStatValue(pUnit, 329, 0);
        if (nBonus)
            nPercent0 += DATATBLS_ApplyRatio(nPercent0, nBonus, 100);
    }
    nMin += DATATBLS_ApplyRatio(nBaseMin, nPercent0, 100);
    nMax += DATATBLS_ApplyRatio(nBaseMax, nPercent0, 100);
    int nPercent1 = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    if (nPercent1)
    {
        const int nBonus = STATLIST_UnitGetStatValue(pUnit, 331, 0);
        if (nBonus)
            nPercent1 += DATATBLS_ApplyRatio(nPercent1, nBonus, 100);
    }
    nMin += DATATBLS_ApplyRatio(nBaseMin, nPercent1, 100);
    nMax += DATATBLS_ApplyRatio(nBaseMax, nPercent1, 100);
    int nPercent2 = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    if (nPercent2)
    {
        const int nBonus = STATLIST_UnitGetStatValue(pUnit, 330, 0);
        if (nBonus)
            nPercent2 += DATATBLS_ApplyRatio(nPercent2, nBonus, 100);
    }
    nMin += DATATBLS_ApplyRatio(nBaseMin, nPercent2, 100);
    nMax += DATATBLS_ApplyRatio(nBaseMax, nPercent2, 100);
    if (*pColor == 0)
        *pColor = 3;
    char szText[32];
    SKILLDESC_FormatDamageRange(nMin, nMax, szText);
    STRING_Assign(pText, szText);
}
