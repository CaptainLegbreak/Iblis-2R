extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
struct D2UnitStrc;
struct D2SkillStrc;
struct SkillRecord_14020BDD0;
struct SkillsTxt_14020BDD0
{
    short nSkillId;                         // 0x00
};
struct Skill_14020BDD0
{
    SkillsTxt_14020BDD0* pSkillsTxt;        // 0x00
};
struct Record_1401B7560{char prefix[0x1C8];int nDamagePercent;};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkillId);   // 0x14006CD90
// iblis: differs only the damage percent at 0x1C8 is read here
int sub_0000000140204FC0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x0000000140204FC0
int sub_0000000140205770(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x0000000140205770
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Skill description: the weapon damage with the skill's damage percent added, then its elemental damage, as "min-max".
// 0x000000014020BDD0
void sub_000000014020BDD0(unsigned char nVersion, D2UnitStrc* pUnit, Skill_14020BDD0* pSkill, SkillRecord_14020BDD0* pRecord,
                          int nLevel, String_140035890* pString, int nIndex, int* pColor)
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
    sub_0000000140204FC0(pUnit, &nMin, &nMax, pColor, 0, 0, (D2SkillStrc*)pSkill, 0, nullptr);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, pSkill->pSkillsTxt->nSkillId);
    int nPercent = 0;
    if (pSkillsTxt)
        nPercent = pSkillsTxt->nDamagePercent;
    nMin += nPercent * nMin / 100;
    nMax += nPercent * nMax / 100;
    // the fifth argument is never read and the link removed it, so its value here is not known
    sub_0000000140205770(pUnit, &nMin, &nMax, pColor, 0, (D2SkillStrc*)pSkill);
    char szText[32];
    int nTop = nMin + 1;
    if (nMin < nMax)
        nTop = nMax;
    sub_0000000140203970(szText, nMin, nTop);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    pString->assign(szText, nLength);
}
