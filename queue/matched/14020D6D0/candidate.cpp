#include "D2Assert.h"

// SKILLDESC_AddPhysDamage (1.14d 0x004EC2E0 in Source/D2Client/UI/SkillDesc.cpp, body from Iblis-Codex), D2R form:
// appends "<label><min>-<max>" (or "+<n>") and a line break for a skill's physical damage, raised by nPercent and
// nBonus; nothing when both ends are 0.

struct D2UnitStrc;
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60
extern void* g_00000001419F0968;   // 0x00000001419F0968

int SKILLS_GetMinPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nUnused);   // 0x0000000140292F40
int SKILLS_GetMaxPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nUnused);   // 0x0000000140293180

inline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

inline const char* D2LANG_GetString(StringView_1401EB9D0 tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

// 0x000000014020D6D0
// nUnused: the fifth argument is never read here, and the callers do not set it.
void SKILLDESC_AddPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, char* szText, int nSkillId, int nUnused, int nSkillLevel, int nPercent, int nBonus)
{
    char szNumber[32];
    int nMin = SKILLS_GetMinPhysDamage(nVersion, pUnit, nSkillId, nSkillLevel, 0) >> 8;
    int nMax = SKILLS_GetMaxPhysDamage(nVersion, pUnit, nSkillId, nSkillLevel, 0) >> 8;
    nMin += ApplyRatio(nMin, nPercent, 100) + nBonus;
    nMax += ApplyRatio(nMax, nPercent, 100) + nBonus;
    if (!nMin && !nMax)
        return;

    if (nMin != nMax)
        sub_0000000140212F60(szNumber, "%d-%d", nMin, nMax);
    else if (nMin >= 0)
        sub_0000000140212F60(szNumber, "+%d", nMin);
    else
        sub_0000000140212F60(szNumber, "%d", nMin);

    sub_0000000140BC5F20(szText, 0x800, (const char*)sub_00000001404C3B50(0x10A0, g_00000001419F0968));
    sub_0000000140BC5F20(szText, 0x800, szNumber);
    sub_0000000140BC5F20(szText, 0x800, D2LANG_GetString(StringView_1401EB9D0("newline", 7)));
}
