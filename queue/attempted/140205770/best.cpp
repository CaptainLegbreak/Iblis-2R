// SKILLDESC_GetElementalDamage: adds the unit's elemental and poison damage to a skill description's range.
// Body from Iblis-Codex's SKILLDESC_GetElementalDamage (1.14d 0x004E89A0, Source/D2Client/UI/SkillDesc.cpp); D2R
// clamps each element's range, takes an unused fifth argument and returns nothing.

#include "D2Assert.h"

struct D2DataTablesSlotStrc;
struct D2DataTablesStrc;
struct D2ElemDamageStatStrc;
struct D2ItemStatCostTxt;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2UnitStrc;

template<class T> inline const T& Max(const T& a, const T& b)
{
    return (a < b) ? b : a;
}
#pragma intrinsic(__debugbreak)

struct D2ElemDamageStatStrc
{
    int nMinStat;                           // 0x00
    int nMaxStat;                           // 0x04
    int nMasteryStat;                       // 0x08
};

struct D2SkillsTxt
{
    char unk0x00[0x24];
    unsigned char nFlags[4];                // 0x24
};

struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListExStrc* pStatListEx;          // 0x88
    char unk0x90[0x12D];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SkillStrc
{
    const D2SkillsTxt* pSkillsTxt;          // 0x00
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    char unk0x08[0x8];
};

struct D2DataTablesStrc
{
    char unk0x00[0x340];
    const unsigned int* pDamBlueStateMask;  // 0x340
    const unsigned int* pDamRedStateMask;   // 0x348
};

D2ItemStatCostTxt* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListExStrc* pStatList, int nLayer_StatId, D2ItemStatCostTxt* pItemStatCostTxtRecord);   // 0x0000000140250F10
extern const D2ElemDamageStatStrc gaElemDamageStats[4];   // 0x0000000149CEF730
extern const int gaElemDamageColors[4];   // 0x0000000149CEF760
void sub_0000000140203280(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor);   // 0x0000000140203280
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{

    if (pUnit)
        return pUnit->nDataSet;
    return 0;
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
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

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
        return 0;
    D2ItemStatCostTxt* pItemStatCostTxtRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return sub_0000000140250F10(pStatListEx, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

inline const D2SkillsTxt* SKILLS_GetSkillsTxtFromSkill(const D2SkillStrc* pSkill)
{
    return pSkill->pSkillsTxt;
}

int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, const unsigned int* pMask);   // 0x000000014029D720

inline int STATES_CheckStateMaskDamBlueOnUnit(D2UnitStrc* pUnit)
{
    const auto* pTables = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit));
    return STATES_CheckStateMaskOnUnit(pUnit, pTables->pDamBlueStateMask);
}

inline int STATES_CheckStateMaskDamRedOnUnit(D2UnitStrc* pUnit)
{
    const auto* pTables = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit));
    return STATES_CheckStateMaskOnUnit(pUnit, pTables->pDamRedStateMask);
}

// 0x0000000140205770
void SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nUnused, D2SkillStrc* pSkill)
{
    for (int i = 0; i < 4; ++i)
    {
        const D2ElemDamageStatStrc& tStats = gaElemDamageStats[i];
        int nMin = STATLIST_UnitGetStatValue(pUnit, tStats.nMinStat, 0);
        int nMax = STATLIST_UnitGetStatValue(pUnit, tStats.nMaxStat, 0);
        if (tStats.nMasteryStat != -1)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, tStats.nMasteryStat, 0);
            if (nMastery)
            {
                nMin += DATATBLS_ApplyRatio(nMin, nMastery, 100);
                nMax += DATATBLS_ApplyRatio(nMax, nMastery, 100);
            }
        }

        nMin = nMin < nMax ? nMin : nMax;
        nMax = nMin > nMax ? nMin : nMax;
        *pMinDamage += nMin;
        *pMaxDamage += nMax;
        if (nMin || nMax)
        {
            *pColor = gaElemDamageColors[i];
        }
    }

    int nPoisonMin = STATLIST_UnitGetStatValue(pUnit, 57, 0);
    int nPoisonMax = STATLIST_UnitGetStatValue(pUnit, 58, 0);
    if (nPoisonMax)
    {
        const int nMastery = STATLIST_UnitGetStatValue(pUnit, 332, 0);
        if (nMastery)
        {
            nPoisonMin += DATATBLS_ApplyRatio(nPoisonMin, nMastery, 100);
            nPoisonMax += DATATBLS_ApplyRatio(nPoisonMax, nMastery, 100);
        }

        int nLength = STATLIST_UnitGetStatValue(pUnit, 101, 0);
        if (nLength <= 0)
        {
            int nCount = STATLIST_UnitGetStatValue(pUnit, 326, 0);
            nCount = Max(1, nCount);
            nLength = STATLIST_UnitGetStatValue(pUnit, 59, 0) / nCount;
        }

        *pColor = 2;
        *pMinDamage += nLength * nPoisonMin >> 8;
        *pMaxDamage += nLength * nPoisonMax >> 8;
    }

    if (*pMaxDamage > 0)
    {
        *pMinDamage = Max(*pMinDamage, 1);
        *pMaxDamage = (*pMinDamage + 1 > *pMaxDamage) ? *pMinDamage + 1 : *pMaxDamage;
    }

    if (pSkill)
    {
        const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtFromSkill(pSkill);
        if (pSkillsTxt && (pSkillsTxt->nFlags[0] & 8))
        {
            sub_0000000140203280(pUnit, pMinDamage, pMaxDamage, pColor);
        }
    }

    if (STATES_CheckStateMaskDamBlueOnUnit(pUnit))
    {
        *pColor = 3;
    }

    if (STATES_CheckStateMaskDamRedOnUnit(pUnit))
    {
        *pColor = 1;
    }
}
