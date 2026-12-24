extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
struct D2UnitStrc;
struct SkillsTxt_1401C9E80 { short nSkillId; };
struct Skill_1401C9E80 { SkillsTxt_1401C9E80* pSkillsTxt; };
struct SkillsRecord_1401C9E80{short skillId;};
struct Record_14006E6C0 { char pad00[0x14]; int nCalc1; int nCalc2; };
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
// iblis: differs only the two calc offsets at 0x14 and 0x18 are read here
struct Object_1401B5340;
int sub_000000014028D340(unsigned char version, Object_1401B5340* unit, int offset, int id, int level);   // 0x000000014028D340
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Context_1401C6BA0 { void* pValue; Context_1401C6BA0(void* p) : pValue(p) {} };
void sub_00000001401C6880(unsigned char nVersion, SkillsRecord_1401C9E80* pRecord, const Context_1401C6BA0& tContext, D2UnitStrc* pUnit,
                          int* pMin, int* pMax, Skill_1401C9E80* pSkill, int nLevel);   // 0x00000001401C6880

// Skill description damage line: the base damage from 0x1401C6880, each end raised by its calc percent, as "min-max".
// 0x00000001401C6BA0
void sub_00000001401C6BA0(unsigned char nVersion, D2UnitStrc* pUnit, Skill_1401C9E80* pSkill, SkillsRecord_1401C9E80* pRecord,
                          int nLevel, String_1400357E0* pString, int nIndex, void* pContext)
{
    if (!pSkill)
        return;
    const Context_1401C6BA0 tContext(pContext);
    if (!pRecord)
        return;
    int nMin = 0;
    int nMax = 0;
    sub_00000001401C6880(nVersion, pRecord, tContext, pUnit, &nMin, &nMax, pSkill, nLevel);
    Record_14006E6C0* pDesc = sub_000000014006E6C0(nVersion, pRecord->skillId);
    int nLow;
    int nHigh;
    if (pDesc)
    {
        const int nBonus1 = sub_000000014028D340(nVersion, (Object_1401B5340*)pUnit, pDesc->nCalc1, pSkill->pSkillsTxt->nSkillId, nLevel);
        nLow = (int)(((float)nBonus1 + 100.0f) / 100.0f * (float)nMin);
        const int nBonus2 = sub_000000014028D340(nVersion, (Object_1401B5340*)pUnit, pDesc->nCalc2, pSkill->pSkillsTxt->nSkillId, nLevel);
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
    sub_00000001401C0B90(szText, nLow, nTop);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    pString->assign(szText, nLength);
}
