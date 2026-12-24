extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
struct D2UnitStrc;
struct D2SkillStrc;
struct SkillDesc_140209FB0;
int sub_0000000140204FC0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x0000000140204FC0
int sub_0000000140205770(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x0000000140205770
void sub_0000000140203580(unsigned char nVersion, D2UnitStrc* pUnit, SkillDesc_140209FB0* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x0000000140203580
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

__forceinline void SetRange(String_140035890* pString, int nMin, int nMax)
{
    char szText[32];
    sub_0000000140203970(szText, nMin, nMax);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    pString->assign(szText, nLength);
}

// Skill description: the weapon damage and the skill's elemental damage; with both, each goes to its own text.
// 0x0000000140209FB0
void sub_0000000140209FB0(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillDesc_140209FB0* pRecord, int nLevel,
                          String_140035890* pText, String_140035890* pText2, int* pColor, int* pColor2)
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
    sub_0000000140204FC0(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0x80, nullptr);
    sub_0000000140205770(pUnit, &nMin, &nMax, pColor, 0, pSkill);
    int nElemMax;
    int nElemMin;
    nElemMin = 0;
    nElemMax = 0;
    *pColor2 = 0;
    sub_0000000140203580(nVersion, pUnit, pRecord, nLevel, &nElemMin, &nElemMax, pColor2);
    if (!nMin && !nMax)
    {
        int nTop = nElemMin + 1;
        if (nElemMin < nElemMax)
            nTop = nElemMax;
        SetRange(pText, nElemMin, nTop);
        *pColor = *pColor2;
        return;
    }
    if (!nElemMin && !nElemMax)
    {
        int nTop = nMin + 1;
        if (nMin < nMax)
            nTop = nMax;
        SetRange(pText, nMin, nTop);
        return;
    }
    SetRange(pText, nMin, nMax);
    SetRange(pText2, nElemMin, nElemMax);
}
