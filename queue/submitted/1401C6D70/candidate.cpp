// SKILLDESC_DrawFullDamageLine
// The damage line of a skill's description: the skill's own physical damage, the share of the weapon's damage it uses
// and its elemental damage as one range. Follows the Debug build's 0x140854F20.
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C6D70
{
    short nSkillId;                         // 0x00
    char unk0x02[0x24D - 0x02];
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
int SKILLS_GetMinPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024C1C0
int SKILLS_GetMinElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C840
int sub_000000014024CAB0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024CAB0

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

inline void SKILLDESC_AddWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nSrcDam, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    if (nSrcDam != 0)
    {
        int nMin = 0;
        int nMax = 0;
        SKILLDESC_GetWeaponDamage(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 128, pItem);
        SKILLDESC_GetElementalDamage(pUnit, &nMin, &nMax, pColor, 0, pSkill);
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

inline void STRING_Assign(String_1400357E0* pString, const char* pText)
{
    pString->assign(pText, *pText ? strlen(pText) : 0);
}

// 0x00000001401C6D70
void SKILLDESC_DrawFullDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C6D70* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, void* pUnused, int* pColor)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;

    int nMinDamage = 0;
    int nMaxDamage = 0;
    int nSrcDam = pSkillsTxtRecord->nSrcDam;
    *pColor = SKILLDESC_GetETypeColor(pSkillsTxtRecord->nEType);
    nMinDamage += SKILLS_GetMinPhysDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 0) >> 8;
    nMaxDamage += SKILLS_GetMaxPhysDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 0) >> 8;
    SKILLDESC_AddWeaponDamage(pUnit, &nMinDamage, &nMaxDamage, pColor, nSrcDam, pSkill, nullptr);
    if (pSkillsTxtRecord->nEType == 5)
    {
        const int nLength = sub_000000014024CAB0(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel);
        const int nMinElem = SKILLS_GetMinElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1);
        const int nMaxElem = SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1);
        nMinDamage += nMinElem * nLength >> 8;
        nMaxDamage += nMaxElem * nLength >> 8;
    }
    else
    {
        nMinDamage += SKILLS_GetMinElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1) >> 8;
        nMaxDamage += SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkillsTxtRecord->nSkillId, nSkillLevel, 1) >> 8;
    }
    char szText[32];
    SKILLDESC_FormatDamageRange(nMinDamage, nMaxDamage, szText);
    STRING_Assign(pText, szText);
}
