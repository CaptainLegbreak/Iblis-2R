// iblis: std:c++17
// SKILLDESC_DrawElemAndMissileDamageLine
// Skill description: the skill's own elemental damage and that of its missile. With both, each goes to its own text; with
// one, it goes to the first. Follows the Debug build's 0x1408576D0.
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C9F30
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
    char unk0x1C[0x1C];
    short nMissile[2];                      // 0x38
};
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
struct Unit;
struct SkillDesc;
void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0
__declspec(noalias) void sub_00000001401C08E0(unsigned char nVersion, D2UnitStrc* pUnit, int nMissileId, int nSkillLevel, int nCalc1, int nCalc2, int* pMin, int* pMax, int* pColor);   // 0x00000001401C08E0
struct Object_1401B5340;
int sub_000000014028D340(unsigned char version, Object_1401B5340* unit, int offset, int id, int level);   // 0x000000014028D340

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

// 0x00000001401C9F30
void SKILLDESC_DrawElemAndMissileDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C9F30* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;
    Record_14006E6C0* pSkillDescTxtRecord = sub_000000014006E6C0(nVersion, SKILLS_GetSkillIdFromSkill(pSkill));
    if (!pSkillDescTxtRecord)
        return;

    int nMin = 0;
    int nMax = 0;
    *pColor = 0;
    sub_00000001401C07A0(nVersion, reinterpret_cast<Unit*>(pUnit), reinterpret_cast<SkillDesc*>(pSkillsTxtRecord), nSkillLevel, &nMin, &nMax, pColor);
    int nMissileMin = 0;
    int nMissileMax = 0;
    *pColor2 = 0;
    if (pSkillDescTxtRecord->nMissile[0] >= 0)
    {
        int nCalc1 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[0], SKILLS_GetSkillIdFromSkill(pSkill), nSkillLevel);
        if (nCalc1 == 0)
            nCalc1 = 1;
        int nCalc2 = SKILLDESC_EvaluateCalc(nVersion, pUnit, pSkillDescTxtRecord->dwDamCalc[1], SKILLS_GetSkillIdFromSkill(pSkill), nSkillLevel);
        if (nCalc2 == 0)
            nCalc2 = 1;
        sub_00000001401C08E0(nVersion, pUnit, pSkillDescTxtRecord->nMissile[0], nSkillLevel, nCalc1, nCalc2, &nMissileMin, &nMissileMax, pColor2);
    }
    if (nMin == 0 && nMax == 0)
    {
        char szText[32];
        SKILLDESC_FormatDamageRange(nMissileMin, nMissileMax, szText);
        STRING_Assign(pText, szText);
        *pColor = *pColor2;
    }
    else if (nMissileMin == 0 && nMissileMax == 0)
    {
        char szText[32];
        sub_00000001401C0B90(szText, nMin, nMax);
        STRING_Assign(pText, szText);
    }
    else
    {
        char szText[32];
        sub_00000001401C0B90(szText, nMin, nMax);
        STRING_Assign(pText, szText);
        char szText2[32];
        sub_00000001401C0B90(szText2, nMissileMin, nMissileMax);
        STRING_Assign(pText2, szText2);
    }
}
