// SKILLDESC_DrawCalcWeaponDamageLine
// Skill description: the weapon damage raised by the record's two damage calcs, for both weapons when the unit wields two.
// Follows the Debug build's 0x1408534B0.
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C51A0
{
    short nSkillId;                         // 0x00
    char unk0x02[0x24C - 0x02];
    unsigned char nHitShift;                // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

typedef void (*GetDamageFn)(unsigned char, D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct Record_14006E6C0
{
    char unk0x00[0x14];
    int dwDamCalc[2];                       // 0x14
};
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
struct Object_1401B5340;
int sub_000000014028D340(unsigned char version, Object_1401B5340* unit, int offset, int id, int level);   // 0x000000014028D340
__declspec(noalias) int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
__declspec(noalias) int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990
struct Unit_14023D4E0;
bool sub_000000014023D4E0(Unit_14023D4E0* pUnit);   // 0x000000014023D4E0
void SKILLDESC_GetFullWeaponDamage(unsigned char nVersion, D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg6, int nArg7, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x00000001401C43F0
// iblis: differs the earlier declaration in 0x00000001401C4E80 is a guess; the function takes the version, unit, range, colour, two calcs, skill, ratio and item (Debug build 0x140852360)
void SKILLDESC_DrawTwoHandDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C51A0* pSkillsTxtRecord, int nSkillLevel, GetDamageFn pfGetDamage, int nCalc1, int nCalc2, String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2, bool bAddElemDamage);   // 0x00000001401C44A0
// iblis: differs the string and calc arguments are typed here, 0x00000001401C4E80 passes them on as int pointers

struct D2SkillStrc
{
    struct SkillsTxtId
    {
        short nSkillId;                     // 0x00
    }* pSkillsTxt;                          // 0x00
};

inline int SKILLS_GetSkillIdFromSkill(D2SkillStrc* pSkill)
{
    return pSkill->pSkillsTxt->nSkillId;
}

inline int SKILLDESC_EvaluateCalc(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D340(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline void SKILLDESC_AddFullWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem)
{
    SKILLDESC_GetWeaponDamage(pUnit, pMinDamage, pMaxDamage, pColor, nArg5, nArg6, pSkill, nRatio, pItem);
    SKILLDESC_GetElementalDamage(pUnit, pMinDamage, pMaxDamage, pColor, 0, pSkill);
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

// 0x00000001401C51A0
void SKILLDESC_DrawCalcWeaponDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C51A0* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;
    Record_14006E6C0* pSkillDescTxtRecord = sub_000000014006E6C0(nVersion, pSkillsTxtRecord->nSkillId);
    if (!pSkillDescTxtRecord)
        return;

    if (sub_000000014023D4E0(reinterpret_cast<Unit_14023D4E0*>(pUnit)))
    {
        const int nCalc1 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[0], SKILLS_GetSkillIdFromSkill(pSkill), nSkillLevel);
        const int nCalc2 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[1], SKILLS_GetSkillIdFromSkill(pSkill), nSkillLevel);
        SKILLDESC_DrawTwoHandDamageLine(nVersion, pUnit, pSkill, pSkillsTxtRecord, nSkillLevel, SKILLDESC_GetFullWeaponDamage, nCalc1, nCalc2, pText, pText2, pColor, pColor2, true);
    }
    else
    {
        int nMin = 0;
        int nMax = 0;
        *pColor = 0;
        const int nCalc1 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[0], SKILLS_GetSkillIdFromSkill(pSkill), nSkillLevel);
        const int nCalc2 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[1], SKILLS_GetSkillIdFromSkill(pSkill), nSkillLevel);
        SKILLDESC_AddFullWeaponDamage(pUnit, &nMin, &nMax, pColor, nCalc1, nCalc2, pSkill, 0, nullptr);
        char szText[32];
        SKILLDESC_FormatDamageRange(nMin, nMax, szText);
        STRING_Assign(pText, szText);
    }
}
