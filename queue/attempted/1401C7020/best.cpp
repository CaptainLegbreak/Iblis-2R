extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)
struct D2UnitStrc;
struct D2SkillStrc;
struct SkillDesc_1401C7020;
int sub_00000001401C21E0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x00000001401C21E0
int sub_00000001401C2990(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
void sub_00000001401C07A0(unsigned char nVersion, D2UnitStrc* pUnit, SkillDesc_1401C7020* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

__forceinline void SetRange(String_1400357E0* pString, int nMin, int nMax)
{
    char szText[32];
    sub_00000001401C0B90(szText, nMin, nMax);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    pString->assign(szText, nLength);
}

// Skill description: the weapon damage and the skill's elemental damage; with both, each goes to its own text.
// 0x00000001401C7020
void sub_00000001401C7020(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillDesc_1401C7020* pRecord, int nLevel,
                          String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2)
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
    sub_00000001401C21E0(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0x80, nullptr);
    sub_00000001401C2990(pUnit, &nMin, &nMax, pColor, 0, pSkill);
    int nElemMax;
    int nElemMin;
    nElemMin = 0;
    nElemMax = 0;
    *pColor2 = 0;
    sub_00000001401C07A0(nVersion, pUnit, pRecord, nLevel, &nElemMin, &nElemMax, pColor2);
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
