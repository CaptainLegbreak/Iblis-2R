// SKILLDESC_DrawWeaponAndSkillDamageLine
// Skill description: the weapon damage and the skill's own elemental damage. With both, each goes to its own text;
// with one, it goes to the first. Follows the Debug build's helpers for the damage range (0x140852510 and next to it).
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct SkillDesc;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// noalias: the caller keeps the skill's two damage values in registers over the later calls (label non-original)
__declspec(noalias) void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990

inline void SKILLDESC_GetFullWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    SKILLDESC_GetWeaponDamage(pUnit, pMinDamage, pMaxDamage, pColor, 0, 0, pSkill, 128, pItem);
    SKILLDESC_GetElementalDamage(pUnit, pMinDamage, pMaxDamage, pColor, 0, pSkill);
}

inline void SKILLDESC_FormatDamageRange(int nMin, int nMax, char* pBuffer)
{
    if (nMin >= nMax)
        nMax = nMin + 1;
    sub_00000001401C0B90(pBuffer, nMin, nMax);
}

inline unsigned long long STRING_Length(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}

inline void STRING_Assign(String_1400357E0* pString, const char* pText)
{
    pString->assign(pText, STRING_Length(pText));
}

// 0x00000001401C7020
void SKILLDESC_DrawWeaponAndSkillDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillDesc* pRecord, int nLevel, String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2)
{
    if (!pSkill || !pRecord)
        return;

    int nMin = 0;
    int nMax = 0;
    *pColor = 0;
    SKILLDESC_GetFullWeaponDamage(pUnit, &nMin, &nMax, pColor, pSkill, nullptr);
    int nElemMin = 0;
    int nElemMax = 0;
    *pColor2 = 0;
    sub_00000001401C07A0(nVersion, reinterpret_cast<Unit*>(pUnit), pRecord, nLevel, &nElemMin, &nElemMax, pColor2);
    if (nMin == 0 && nMax == 0)
    {
        char szText[32];
        SKILLDESC_FormatDamageRange(nElemMin, nElemMax, szText);
        STRING_Assign(pText, szText);
        *pColor = *pColor2;
    }
    else if (nElemMin == 0 && nElemMax == 0)
    {
        char szText[32];
        SKILLDESC_FormatDamageRange(nMin, nMax, szText);
        STRING_Assign(pText, szText);
    }
    else
    {
        char szText[32];
        sub_00000001401C0B90(szText, nMin, nMax);
        STRING_Assign(pText, szText);
        char szText2[32];
        sub_00000001401C0B90(szText2, nElemMin, nElemMax);
        STRING_Assign(pText2, szText2);
    }

}
