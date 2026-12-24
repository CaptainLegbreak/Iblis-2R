#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct String_1400357E0;

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char _unk0x02[0x24C - 0x02];
    unsigned char nToHitShift;              // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char _unk0x24E[0x250 - 0x24E];
    int dwMinDam;                           // 0x250
    int dwMaxDam;                           // 0x254
    char _unk0x258[0x284 - 0x258];
    unsigned char nEType;                   // 0x284
};

struct Param2_1400648B0
{
    unsigned long long value;               // 0x00
};

int sub_000000014024C5B0(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bApplyMastery);   // 0x000000014024C840
int sub_00000001401C21E0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x00000001401C21E0
int sub_00000001401C2990(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
void sub_00000001401C0B90(char* szBuffer, int nMin, int nMax);   // 0x00000001401C0B90
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* szText, Param2_1400648B0 nCount);   // 0x00000001400648B0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline void SKILLDESC_AddScaledWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nRatio, D2SkillStrc* pSkill, D2UnitStrc* pItem)
{
    if (!nRatio)
    {
        return;
    }

    int nMin = 0;
    int nMax = 0;
    sub_00000001401C21E0(pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 128, pItem);
    sub_00000001401C2990(pUnit, &nMin, &nMax, pColor, 0, pSkill);
    *pMinDamage += nMin * nRatio / 128;
    *pMaxDamage += nMax * nRatio / 128;
}

inline int SKILLDESC_GetETypeColor(int nEType)
{
    switch (nEType)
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

// Adds a skill's elemental damage to a description line and gives the line the element's colour.
// After Iblis-Codex's SKILLDESC_DrawElementalDamageLine.
// 0x00000001401C77B0
void SKILLDESC_DrawElementalDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2SkillsTxt* pSkillsTxt, int nSkillLevel, String_1400357E0* pText, void* pUnused, int* pColor)
{
    if (!pSkill)
    {
        return;
    }

    if (!pSkillsTxt)
    {
        return;
    }

    const int nShift = pSkillsTxt->nToHitShift;
    const int nMinElem = (pSkillsTxt->dwMinDam << nShift) + sub_000000014024C5B0(nVersion, pUnit, pSkillsTxt->nSkillId, nSkillLevel, 1);
    const int nMaxElem = (pSkillsTxt->dwMaxDam << nShift) + SKILLS_GetMaxElemDamage(nVersion, pUnit, pSkillsTxt->nSkillId, nSkillLevel, 1);
    *pColor = SKILLDESC_GetETypeColor(pSkillsTxt->nEType);
    int nMin = nMinElem * 75 >> 8;
    int nMax = nMaxElem * 75 >> 8;
    SKILLDESC_AddScaledWeaponDamage(pUnit, &nMin, &nMax, pColor, pSkillsTxt->nSrcDam, pSkill, nullptr);

    char szDamage[0x20];
    sub_00000001401C0B90(szDamage, nMin, nMin < nMax ? nMax : nMin + 1);
    if (szDamage[0])
    {
        Param2_1400648B0 tCount;
        tCount.value = strlen(szDamage);
        sub_00000001400648B0(pText, szDamage, tCount);
    }
}
