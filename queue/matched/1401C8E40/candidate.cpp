extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
struct D2UnitStrc;
struct D2SkillStrc;
struct SkillRecord_1401C8E40;
struct SkillsTxt_1401C8E40
{
    short nSkillId;                         // 0x00
};
struct Skill_1401C8E40
{
    SkillsTxt_1401C8E40* pSkillsTxt;        // 0x00
};
struct Record_1401B7560{char prefix[0x1C8];int nDamagePercent;};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x140067390
// iblis: differs only the damage percent at 0x1C8 is read here
int sub_00000001401C21E0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x00000001401C21E0
int sub_00000001401C2990(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Skill description: the weapon damage with the skill's damage percent added, then its elemental damage, as "min-max".
// 0x00000001401C8E40
void sub_00000001401C8E40(unsigned char nVersion, D2UnitStrc* pUnit, Skill_1401C8E40* pSkill, SkillRecord_1401C8E40* pRecord,
                          int nLevel, String_1400357E0* pString, int nIndex, int* pColor)
{
    if (!pSkill)
        return;
    if (!pRecord)
        return;
    int nMax;
    int nMin;
    nMin = 0;
    nMax = 0;
    *pColor = 0;
    sub_00000001401C21E0(pUnit, &nMin, &nMax, pColor, 0, 0, (D2SkillStrc*)pSkill, 0, nullptr);
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, pSkill->pSkillsTxt->nSkillId);
    int nPercent = 0;
    if (pSkillsTxt)
        nPercent = pSkillsTxt->nDamagePercent;
    nMin += nPercent * nMin / 100;
    nMax += nPercent * nMax / 100;
    // the fifth argument is never read and the link removed it, so its value here is not known
    sub_00000001401C2990(pUnit, &nMin, &nMax, pColor, 0, (D2SkillStrc*)pSkill);
    char szText[32];
    int nTop = nMin + 1;
    if (nMin < nMax)
        nTop = nMax;
    sub_00000001401C0B90(szText, nMin, nTop);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    pString->assign(szText, nLength);
}
