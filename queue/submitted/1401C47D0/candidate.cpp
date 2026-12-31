// SKILLDESC_DrawWeaponAndFullSkillDamageLine
// Skill description: the share of the weapon's damage the skill uses and the skill's own damage. With both, each goes to
// its own text; with one, it goes to the first. Follows the Debug build's 0x140852890.
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C47D0
{
    short nSkillId;                         // 0x00
    char unk0x02[0x24C - 0x02];
    unsigned char nHitShift;                // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
__declspec(noalias) void SKILLDESC_AddElementalStatDamage(Unit* pUnit, int* pMin, int* pMax, unsigned char nEType);   // 0x00000001401C3060
int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0
int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
int SKILLS_GetMinPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024C1C0
int SKILLS_GetMinElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C840

inline int SKILLDESC_GetETypeColor(int nEType)
{
    switch (nEType)
    {
    case 1:
        return 1;
    case 2:
        return 9;
    case 4:
        return 3;
    case 3:
        return 3;
    case 5:
        return 2;
    default:
        return 0;
    }
}

inline void SKILLDESC_GetFullWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem)
{
    SKILLDESC_GetWeaponDamage(pUnit, pMinDamage, pMaxDamage, pColor, nArg5, nArg6, pSkill, nRatio, pItem);
    SKILLDESC_GetElementalDamage(pUnit, pMinDamage, pMaxDamage, pColor, 0, pSkill);
}

inline void SKILLDESC_AddWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nSrcDam, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    if (nSrcDam != 0)
    {
        int nMin = 0;
        int nMax = 0;
        SKILLDESC_GetFullWeaponDamage(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 128, pItem);
        *pMinDamage += nMin * nSrcDam / 128;
        *pMaxDamage += nMax * nSrcDam / 128;
    }
}

inline void SKILLDESC_FormatDamageRange(int nMin, int nMax, char* pBuffer)
{
    if (nMin >= nMax)
        nMax = nMin + 1;
    sub_00000001401C0B90(pBuffer, nMin, nMax);
}

inline void SKILLDESC_FormatNumber(char* pBuffer, int nValue, bool bSign)
{
    if (bSign && nValue >= 0)
        sub_00000001401CFEF0(pBuffer, "+%d", nValue);
    else
        sub_00000001401CFEF0(pBuffer, "%d", nValue);
}

inline void STRING_Assign(String_1400357E0* pString, const char* pText)
{
    pString->assign(pText, *pText ? strlen(pText) : 0);
}

// 0x00000001401C47D0
void SKILLDESC_DrawWeaponAndFullSkillDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C47D0* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;

    int nWeaponMin = 0;
    int nWeaponMax = 0;
    int nSrcDam = pSkillsTxtRecord->nSrcDam;
    *pColor = 0;
    SKILLDESC_AddWeaponDamage(pUnit, &nWeaponMin, &nWeaponMax, pColor, nSrcDam, pSkill, nullptr);
    int nMin = 0;
    int nMax = 0;
    *pColor2 = SKILLDESC_GetETypeColor(pSkillsTxtRecord->nEType);
    nMin += SKILLS_GetMinPhysDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 0) >> 8;
    nMax += SKILLS_GetMaxPhysDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 0) >> 8;
    nMin += SKILLS_GetMinElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1) >> 8;
    nMax += SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1) >> 8;
    SKILLDESC_AddElementalStatDamage(reinterpret_cast<Unit*>(pUnit), &nMin, &nMax, pSkillsTxtRecord->nEType);
    char szText[32];
    if (nWeaponMin == 0 && nWeaponMax == 0)
    {
        if (nMax < nMin)
            SKILLDESC_FormatNumber(szText, nMin, false);
        else
            SKILLDESC_FormatDamageRange(nMin, nMax, szText);
        STRING_Assign(pText, szText);
        *pColor = *pColor2;
    }
    else if (nMin == 0 && nMax == 0)
    {
        if (nWeaponMax < nWeaponMin)
            SKILLDESC_FormatNumber(szText, nWeaponMin, false);
        else
            SKILLDESC_FormatDamageRange(nWeaponMin, nWeaponMax, szText);
        STRING_Assign(pText, szText);
    }
    else
    {
        char szText1[32];
        sub_00000001401C0B90(szText1, nWeaponMin, nWeaponMax);
        STRING_Assign(pText, szText1);
        char szText2[32];
        sub_00000001401C0B90(szText2, nMin, nMax);
        STRING_Assign(pText2, szText2);
    }
}
