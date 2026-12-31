// iblis: std:c++17
// SKILLDESC_DrawCalcWeaponAndElemDamageLine
// Skill description: the weapon damage, raised by the record's two damage calcs, and the skill's own elemental damage. With
// both, each goes to its own text; with one, it goes to the first. Follows the Debug build's 0x140857340.
#include <cstring>


struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C9BB0
{
    short nSkillId;                         // 0x00
    char unk0x02[0x24C - 0x02];
    unsigned char nHitShift;                // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct Record_14006E6C0
{
    char unk0x00[0x14];
    int dwDamCalc[2];                       // 0x14
};
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
struct Unit;
struct SkillDesc;
void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0
struct Object_1401B5340;
int sub_000000014028D340(unsigned char version, Object_1401B5340* unit, int offset, int id, int level);   // 0x000000014028D340
int SKILLDESC_GetWeaponDamage(D2UnitStrc*, int*, int*, int*, int, int, D2SkillStrc*, int, D2UnitStrc*);   // 0x00000001401C21E0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990

inline int SKILLDESC_EvaluateCalc(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D340(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline void SKILLDESC_GetFullWeaponDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, int nArg6, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem)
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

// 0x00000001401C9BB0
void SKILLDESC_DrawCalcWeaponAndElemDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C9BB0* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pTextArg, String_1400357E0* pText2, int* pColor, int* pColor2)
{
    String_1400357E0* const& pText = pTextArg;

    if (!pSkill || !pSkillsTxtRecord)
        return;
    const int nSkillId = pSkillsTxtRecord->nSkillId;
    Record_14006E6C0* pSkillDescTxtRecord = sub_000000014006E6C0(nVersion, nSkillId);
    if (!pSkillDescTxtRecord)
        return;

    {
        int nMin = 0;
        int nMax = 0;
        *pColor = 0;
        const int nCalc1 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[0], nSkillId, nSkillLevel);
        const int nCalc2 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[1], nSkillId, nSkillLevel);
        SKILLDESC_GetFullWeaponDamage(pUnit, &nMin, &nMax, pColor, nCalc1, nCalc2, pSkill, 128, nullptr);
        {
            int nElemMin = 0;
            int nElemMax = 0;
            *pColor2 = 0;
            sub_00000001401C07A0(nVersion, reinterpret_cast<Unit*>(pUnit), reinterpret_cast<SkillDesc*>(pSkillsTxtRecord), nSkillLevel, &nElemMin, &nElemMax, pColor2);
            if (nMin == 0 && nMax == 0)
            {
                char szText[32];
                SKILLDESC_FormatDamageRange(nElemMin, nElemMax, szText);
                STRING_Assign(pText, szText);
                *pColor = *pColor2;
            }
            else
            {
                const int nHigh = nElemMax;
                const int nLow = nElemMin;
                if (nLow == 0 && nHigh == 0)
                {
                    char szText[32];
                    SKILLDESC_FormatDamageRange(nMin, nMax, szText);
                    STRING_Assign(pText, szText);
                }
                else
                {
                    char szText[32];
                    char szText2[32];
                    sub_00000001401C0B90(szText, nMin, nMax);
                    STRING_Assign(pText, szText);
                    sub_00000001401C0B90(szText2, nLow, nHigh);
                    STRING_Assign(pText2, szText2);
                }
            }
        }
    }
}
