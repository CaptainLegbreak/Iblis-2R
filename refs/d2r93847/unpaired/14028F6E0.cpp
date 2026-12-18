// Based on Iblis-Codex's SKILLDESC_AddProgressiveDamage (1.14d 0x004E7120, Source/D2Client/UI/SkillDesc.cpp): adds
// the damage of the unit's progressive (charge-up) states to the skill description's min/max damage and picks the
// colour of the element. D2R walks the progressive-state list as a range, reads the stats with the data set,
// checks the table sizes through NarrowCast (as verified 0x140418AA0) and asserts the aura stat id.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

using Size = unsigned long long;

struct D2SkillsTxt
{
    char _unk0x00[0x74];
    short aAuraStatIds74[6];                         // +0x74
};

struct D2SkillDescTxt
{
    char _unk0x00[0x1C];
    unsigned char nPrgDamElem[3];                    // +0x1C
    char _unk0x1F[0x1];
    unsigned int dwProgDmgMin[3];                    // +0x20
    unsigned int dwProgDmgMax[3];                    // +0x2C
};

struct D2StateIdVector
{
    short* pData;
    Size nSize;

    short* begin() const { return pData; }
    short* end() const { return pData + nSize; }
};

struct D2DataTables
{
    char _unk0x000[0x420];
    D2StateIdVector tProgressiveStates;              // +0x420
    char _unk0x430[0x11B8 - 0x430];
    Size nSkillsTxtRecordCount;                      // +0x11B8
    char _unk0x11C0[0x1260 - 0x11C0];
    Size nItemStatCostTxtRecordCount;                // +0x1260
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
const D2SkillDescTxt* sub_0000000140088850(unsigned char nDataSet, int nSkillId);   // 0x0000000140088850
// iblis: differs the skill desc row of a skill (data set, skill id); the one other caller typed it with two void* arguments
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, unsigned short nLayer); // 0x00000001402F5DF0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int sub_0000000140338340(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bElem);   // 0x0000000140338340
int sub_00000001403387D0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bElem);   // 0x00000001403387D0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_00000001403B5000(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5000

template <typename T, typename U>
inline T NarrowCast(U nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nResult) == nValue && (nResult < T()) == (nValue < U()));
    return nResult;
}

static __forceinline int SKILLDESC_GetETypeColor(unsigned char nElemType)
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

// 0x000000014028F6E0
void SKILLDESC_AddProgressiveDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    for (const short nState : DATATBLS_GetDataTables(nDataSet)->tProgressiveStates)
    {
        if (STATES_CheckState(pUnit, nState))
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
            if (pStatList)
            {
                const int nSkillId = STATLIST_GetStatValue(nDataSet, pStatList, 350, 0);
                if (0 < nSkillId && nSkillId < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nSkillsTxtRecordCount))
                {
                    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
                    if (pSkillsTxt)
                    {
                        const int nSkillLevel = STATLIST_GetStatValue(nDataSet, pStatList, 351, 0);
                        if (nSkillLevel > 0)
                        {
#line 246 "D2Client\\src\\UI\\SkillDesc.cpp"
                            D2_ASSERT(pSkillsTxt->aAuraStatIds74[0] >= 0 && pSkillsTxt->aAuraStatIds74[0] < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nItemStatCostTxtRecordCount));
                            if (pSkillsTxt->aAuraStatIds74[0] >= 0 && pSkillsTxt->aAuraStatIds74[0] < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nItemStatCostTxtRecordCount))
                            {
                                const int nCharges = STATLIST_GetStatValue(nDataSet, pStatList, pSkillsTxt->aAuraStatIds74[0], 0);
                                if (nCharges > 0)
                                {
                                    const D2SkillDescTxt* pSkillDescTxt = sub_0000000140088850(nDataSet, nSkillId);
                                    if (!pSkillDescTxt)
                                    {
                                        *pMinDamage += sub_00000001403387D0(nDataSet, pUnit, nSkillId, nSkillLevel, 1) >> 8;
                                        *pMaxDamage += sub_0000000140338340(nDataSet, pUnit, nSkillId, nSkillLevel, 1) >> 8;
                                    }
                                    else
                                    {
                                        const int nIndex = (nCharges > 1 ? nCharges : 1) < 3 ? (nCharges > 1 ? nCharges : 1) : 3;

                                        const int const tValue = nIndex - 1;
                                        *pMinDamage += sub_00000001403B5000(nDataSet, pUnit, pSkillDescTxt->dwProgDmgMin[tValue], nSkillId, nSkillLevel);
                                        *pMaxDamage += sub_00000001403B5000(nDataSet, pUnit, pSkillDescTxt->dwProgDmgMax[tValue], nSkillId, nSkillLevel);
                                        const unsigned char* pElem = pSkillDescTxt->nPrgDamElem;
                                        if (pElem[tValue] > 0 && pElem[tValue] < 13)
                                            *pColor = SKILLDESC_GetETypeColor(pElem[tValue]);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
