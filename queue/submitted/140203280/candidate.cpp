// SKILLDESC_AddProgressiveDamage (Iblis-Codex 0x004E7120, Source/D2Client/UI/SkillDesc.cpp): adds the damage of the
// unit's progressive (charge-up) states to a skill description's damage and picks the colour of the element.
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x000[0x1BD];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2StatListStrc;
struct D2ItemStatCostTxt;

struct D2SkillsTxt
{
    char _unk0x000[0x74];
    short aAuraStatIds74[6];                // 0x74
};

struct D2SkillDescTxt
{
    char _unk0x000[0x1C];
    unsigned char nPrgDamElem[3];           // 0x1C
    char _unk0x01F[0x20 - 0x1F];
    int dwProgDmgMin[3];           // 0x20
    int dwProgDmgMax[3];           // 0x2C
};

struct D2StateIdVector
{
    short* pData;                           // 0x00
    unsigned long long nSize;               // 0x08

    short* begin() const { return pData; }
    short* end() const { return pData + nSize; }
};

struct D2DataTablesStrc
{
    char _unk0x000[0x458];
    D2StateIdVector tProgressiveStates;     // 0x458
    char _unk0x468[0x11F0 - 0x468];
    unsigned long long nSkillsTxtCount;   // 0x11F0
    char _unk0x11F8[0x1298 - 0x11F8];
    unsigned long long nItemStatCostTxtRecordCount;   // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
unsigned int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
// iblis: differs the same objects, seen through the types this unit names
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same objects, seen through the types this unit names
D2ItemStatCostTxt* SKILLS_GetItemStatCostTxtRecord(unsigned char nDataSet, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same objects, seen through the types this unit names
int STATLIST_GetStatValueByKey(D2StatListStrc* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x0000000140250EA0
// iblis: differs the same objects, seen through the types this unit names
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x000000014006CD90
// iblis: differs the same objects, seen through the types this unit names
D2SkillDescTxt* TEXT_GetSkillDescTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140078600
// iblis: differs the same objects, seen through the types this unit names
int SKILLS_GetMinElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x0000000140293570
// iblis: differs the same objects, seen through the types this unit names
int SKILLS_GetMaxElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x0000000140293800
// iblis: differs the same objects, seen through the types this unit names
int SKILLS_EvaluateSkillDescFormula(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1710
// iblis: differs the same objects, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit && pUnit->nDataSet >= 1 && pUnit->nDataSet <= 3);
    return pUnit->nDataSet;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}

inline int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    D2ItemStatCostTxt* pRecord = SKILLS_GetItemStatCostTxtRecord(nDataSet, nStatId);
    return pRecord ? STATLIST_GetStatValueByKey(pStatList, (nStatId << 16) | nLayer, pRecord) : 0;
}

inline int SKILLDESC_GetETypeColor(unsigned char nElemType)
{
    switch (nElemType)
    {
    case 1:
        return 1;
    case 2:
        return 9;
    case 3:
    case 4:
        return 3;
    case 5:
        return 2;
    }
    return 0;
}

// 0x0000000140203280
void SKILLDESC_AddProgressiveDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    for (const short nState : DATATBLS_GetDataTables(nDataSet)->tProgressiveStates)
    {
        if (!STATES_CheckState(pUnit, nState))
            continue;
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
        if (!pStatList)
            continue;
        const int nSkillId = STATLIST_GetStatValue(nDataSet, pStatList, 350, 0);
        if (nSkillId > 0 && nSkillId < (int)DATATBLS_GetDataTables(nDataSet)->nSkillsTxtCount)
        {
            const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
            if (pSkillsTxt)
            {
                const int nSkillLevel = STATLIST_GetStatValue(nDataSet, pStatList, 351, 0);
                if (nSkillLevel > 0)
                {
                    const short nStatId = pSkillsTxt->aAuraStatIds74[0];
                    if (nStatId >= 0 && nStatId < (int)DATATBLS_GetDataTables(nDataSet)->nItemStatCostTxtRecordCount)
                    {
                        const int nCharges = STATLIST_GetStatValue(nDataSet, pStatList, nStatId, 0);
                        if (nCharges > 0)
                        {
                            const D2SkillDescTxt* pSkillDescTxt = TEXT_GetSkillDescTxtRecord(nDataSet, nSkillId);
                            if (!pSkillDescTxt)
                            {
                                *pMinDamage += SKILLS_GetMinElemDamage(nDataSet, pUnit, nSkillId, nSkillLevel, 1) >> 8;
                                *pMaxDamage += SKILLS_GetMaxElemDamage(nDataSet, pUnit, nSkillId, nSkillLevel, 1) >> 8;
                            }
                            else
                            {
                                const int nIndex = (nCharges > 1 ? nCharges : 1) < 3 ? (nCharges > 1 ? nCharges : 1) : 3;
                                *pMinDamage += SKILLS_EvaluateSkillDescFormula(nDataSet, pUnit, pSkillDescTxt->dwProgDmgMin[nIndex - 1], nSkillId, nSkillLevel);
                                *pMaxDamage += SKILLS_EvaluateSkillDescFormula(nDataSet, pUnit, pSkillDescTxt->dwProgDmgMax[nIndex - 1], nSkillId, nSkillLevel);
                                const unsigned char* pElem = pSkillDescTxt->nPrgDamElem;
                                if (pElem[nIndex - 1] > 0 && pElem[nIndex - 1] < 13)
                                    *pColor = SKILLDESC_GetETypeColor(pElem[nIndex - 1]);
                            }
                        }
                    }
                }
            }
        }
    }
}
