extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
struct D2UnitStrc;
struct SkillsTxt_14020CE10 { short nSkillId; };
struct Skill_14020CE10 { SkillsTxt_14020CE10* pSkillsTxt; };
struct SkillsRecord_14020CE10{short skillId;};
struct Record_140078600 { char pad00[0x14]; int nCalc1; int nCalc2; };
Record_140078600* sub_0000000140078600(unsigned char nType, int nId);   // 0x0000000140078600
// iblis: differs only the two calc offsets at 0x14 and 0x18 are read here
struct Object_1402019A0;
int sub_00000001402C1710(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1710
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct Context_140209B30 { void* pValue; Context_140209B30(void* p) : pValue(p) {} };
void sub_0000000140209810(unsigned char nVersion, SkillsRecord_14020CE10* pRecord, const Context_140209B30& tContext, D2UnitStrc* pUnit,
                          int* pMin, int* pMax, Skill_14020CE10* pSkill, int nLevel);   // 0x0000000140209810

// Skill description damage line: the base damage from 0x140209810, each end raised by its calc percent, as "min-max".
// 0x0000000140209B30
void sub_0000000140209B30(unsigned char nVersion, D2UnitStrc* pUnit, Skill_14020CE10* pSkill, SkillsRecord_14020CE10* pRecord,
                          int nLevel, String_140035890* pString, int nIndex, void* pContext)
{
    if (!pSkill)
        return;
    const Context_140209B30 tContext(pContext);
    if (!pRecord)
        return;
    int nMin = 0;
    int nMax = 0;
    sub_0000000140209810(nVersion, pRecord, tContext, pUnit, &nMin, &nMax, pSkill, nLevel);
    Record_140078600* pDesc = sub_0000000140078600(nVersion, pRecord->skillId);
    int nLow;
    int nHigh;
    if (pDesc)
    {
        const int nBonus1 = sub_00000001402C1710(nVersion, (Object_1402019A0*)pUnit, pDesc->nCalc1, pSkill->pSkillsTxt->nSkillId, nLevel);
        nLow = (int)(((float)nBonus1 + 100.0f) / 100.0f * (float)nMin);
        const int nBonus2 = sub_00000001402C1710(nVersion, (Object_1402019A0*)pUnit, pDesc->nCalc2, pSkill->pSkillsTxt->nSkillId, nLevel);
        nHigh = (int)(((float)nBonus2 + 100.0f) / 100.0f * (float)nMax);
    }
    else
    {
        nLow = nMin;
        nHigh = nMax;
    }
    char szText[32];
    int nTop = nHigh;
    if (nLow >= nHigh)
        nTop = nLow + 1;
    sub_0000000140203970(szText, nLow, nTop);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    pString->assign(szText, nLength);
}
