// 0x0000000140571700  Source/D2Game/Skills/SkillAss.cpp
// Picks one of a skill's three shorts at +0x68 by the stat (+0x74) the unit carries in the skill's state
// (+0xA0), clamped to 1..3, for skills with the flag at 0x141D996D8; the first otherwise. -1 without a record.
#include "D2Assert.h"

struct D2UnitStrc;

// d2match: context Max
template <typename T> __forceinline const T& Max(const T& a, const T& b) { return (a < b) ? b : a; }
// d2match: context Min
template <typename T> __forceinline const T& Min(const T& a, const T& b) { return (b < a) ? b : a; }
struct D2StatListStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char nFlags24;                          // +0x24
    char _unk0x25[0x43];
    short aVariant68[3];                             // +0x68
    char _unk0x6E[0x6];
    short n74;                                       // +0x74
    char _unk0x76[0x2A];
    short nAuraSourceState;                          // +0xA0
};

extern const unsigned int gInTownMask; // 0x0000000141D996D8
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int sub_00000001402141E0(unsigned char nDataSet);   // 0x00000001402141E0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer);   // 0x00000001402F5DF0

// 0x0000000140571700
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return -1;
    }

    if (pSkillsTxtRecord->nFlags24 & gInTownMask)
    {
#line 675 "D2Game\\src\\Skills\\SkillAss.cpp"
        D2_ASSERT(pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(nDataSet));
        if (pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(nDataSet))
        {
#line 680 "D2Game\\src\\Skills\\SkillAss.cpp"
            D2_ASSERT(pSkillsTxtRecord->n74 >= 0 && pSkillsTxtRecord->n74 < sub_00000001402141E0(nDataSet));
            if (pSkillsTxtRecord->n74 >= 0 && pSkillsTxtRecord->n74 < sub_00000001402141E0(nDataSet))
            {
                D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraSourceState);
                if (pStatList)
                {
                    const int nVariant = Min(3, Max(1, STATLIST_GetStatValue(nDataSet, pStatList, pSkillsTxtRecord->n74, 0)));
                    return pSkillsTxtRecord->aVariant68[nVariant - 1];
                }
            }
        }
    }

    return pSkillsTxtRecord->aVariant68[0];
}
