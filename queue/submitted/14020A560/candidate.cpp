// A skill description's damage range over the skill's length: the elemental damage, scaled by two of the description's
// formulas (per 12 frames, in 256ths), written into the text, and the color of the element.
#include <cstring>

struct Unit;
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
};
struct SkillDesc
{
    short nSkillId;                         // 0x00
    char pad[0x282];
    unsigned char element;                  // 0x284
};
struct D2SkillDescTxt
{
    char pad00[0x14];
    int dwCalcA;                            // 0x14
    int dwCalcB;                            // 0x18
};

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

D2SkillDescTxt* TEXT_GetSkillDescTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140078600
// iblis: differs the same objects, seen through the types this unit names
int SKILLS_GetMinElemDamage(unsigned char nDataSet, Unit* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x0000000140293570
int SKILLS_GetMaxElemDamage(unsigned char nDataSet, Unit* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x0000000140293800
int SKILLS_EvaluateSkillDescFormula(unsigned char nDataSet, Unit* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1710
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970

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

// 0x000000014020A560
void sub_000000014020A560(unsigned char nDataSet, Unit* pUnit, D2SkillStrc* pSkill, SkillDesc* pSkillDesc, int nSkillLevel, String_140035890* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pSkillDesc)
        return;

    D2SkillDescTxt* pSkillDescTxt = TEXT_GetSkillDescTxtRecord(nDataSet, pSkillDesc->nSkillId);
    if (!pSkillDescTxt)
        return;

    const int nMin = SKILLS_GetMinElemDamage(nDataSet, pUnit, pSkillDesc->nSkillId, nSkillLevel, 1);
    const int nMax = SKILLS_GetMaxElemDamage(nDataSet, pUnit, pSkillDesc->nSkillId, nSkillLevel, 1);
    *pColor = SKILLDESC_GetETypeColor(pSkillDesc->element);
    int nA = SKILLS_EvaluateSkillDescFormula(nDataSet, pUnit, pSkillDescTxt->dwCalcA, pSkill->pSkillsTxt->nSkillId, nSkillLevel);
    if (!nA)
        nA = 1;
    int nB = SKILLS_EvaluateSkillDescFormula(nDataSet, pUnit, pSkillDescTxt->dwCalcB, pSkill->pSkillsTxt->nSkillId, nSkillLevel);
    if (!nB)
        nB = 1;
    const int nLow = (nMin * nA * 12 / nB) >> 8;
    const int nHigh = (nMax * nA * 12 / nB) >> 8;
    char szRange[32];
    int nTop = nHigh;
    if (nLow >= nHigh)
        nTop = nLow + 1;
    sub_0000000140203970(szRange, nLow, nTop);
    pText->assign(szRange, szRange[0] ? strlen(szRange) : 0);
}
