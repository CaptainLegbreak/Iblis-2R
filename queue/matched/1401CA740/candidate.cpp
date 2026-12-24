#include "D2Assert.h"

// SKILLDESC_AddPhysDamage (1.14d 0x004EC2E0 in Source/D2Client/UI/SkillDesc.cpp, body from Iblis-Codex), D2R form:
// appends "<label><min>-<max>" (or "+<n>") and a line break for a skill's physical damage, raised by nPercent and
// nBonus; nothing when both ends are 0.

struct D2UnitStrc;
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0
extern void* g_00000001419018F8;   // 0x00000001419018F8

int SKILLS_GetMinPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nUnused);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nUnused);   // 0x000000014024C1C0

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

inline const char* D2LANG_GetString(StringView_1401A9400 tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

// 0x00000001401CA740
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
        sub_00000001401CFEF0(szNumber, "%d-%d", nMin, nMax);
    else if (nMin >= 0)
        sub_00000001401CFEF0(szNumber, "+%d", nMin);
    else
        sub_00000001401CFEF0(szNumber, "%d", nMin);

    sub_0000000140B4BB80(szText, 0x800, (const char*)sub_0000000140477C70(0x10A0, g_00000001419018F8));
    sub_0000000140B4BB80(szText, 0x800, szNumber);
    sub_0000000140B4BB80(szText, 0x800, D2LANG_GetString(StringView_1401A9400("newline", 7)));
}
