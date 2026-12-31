// iblis: std:c++17
// SKILLDESC_DrawThrowAndSkillDamageLine
// Skill description: the share of the throwing damage the skill uses and the skill's own elemental damage. With both, each
// goes to its own text; with one, it goes to the first. Follows the Debug build's 0x140854640.
#include <cstring>

struct D2UnitStrc;
struct D2SkillStrc;
struct Unit;
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// the damage fields of a skills.txt record; the tree calls 0x24D nHitClass, here it is the share of the weapon damage in 128ths
struct SkillsTxt_1401C65C0
{
    short nSkillId;                         // 0x00
    char unk0x02[0x24C - 0x02];
    unsigned char nHitShift;                // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x284 - 0x24E];
    unsigned char nEType;                   // 0x284
};

void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct Unit;
struct SkillDesc;
void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0
__declspec(noalias) void SKILLDESC_ThrowDamageCallback(unsigned char nVersion, D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg6, int nArg7, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem);   // 0x00000001401C54D0
// iblis: differs the other units only take its address, as void(); 0x00000001401C64A0 calls it with these arguments

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nValue * nMultiplier / nDivisor;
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

// 0x00000001401C65C0
void SKILLDESC_DrawThrowAndSkillDamageLine(unsigned char nVersion, D2UnitStrc* pUnit, D2SkillStrc* pSkill, SkillsTxt_1401C65C0* pSkillsTxtRecord, int nSkillLevel, String_1400357E0* pText, String_1400357E0* pText2, int* pColor, int* pColor2)
{
    if (!pSkill || !pSkillsTxtRecord)
        return;

    int nMin = 0;
    int nMax = 0;
    {
        *pColor = 0;
        int nSrcDam = pSkillsTxtRecord->nSrcDam;
        SKILLDESC_ThrowDamageCallback(nVersion, pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0, nullptr);
        nMin = DATATBLS_ApplyRatio(nMin, nSrcDam, 128);
        nMax = DATATBLS_ApplyRatio(nMax, nSrcDam, 128);
    }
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
                sub_00000001401C0B90(szText, nMin, nMax);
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
