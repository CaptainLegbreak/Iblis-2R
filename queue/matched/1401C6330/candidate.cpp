// A skill description's damage range scaled by the description's percent (in 128ths), passed through the elemental
// adjustment 0x1401C07A0 and written into the text with its color.
#include <cstring>
struct Unit;
struct SkillDesc
{
    char pad000[0x24D];
    unsigned char nDamagePercent;           // 0x24D
};
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_00000001401C54D0(unsigned char nVersion, Unit* pUnit, int* pMin, int* pMax, int* pColor, int nUnk6, int nUnk7, void* pSkill, int nUnk9, void* pWeapon);   // 0x00000001401C54D0
// iblis: differs with the arguments that this caller sets up
void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0

// 0x00000001401C6330
void sub_00000001401C6330(unsigned char nVersion, Unit* pUnit, void* pSkill, SkillDesc* pSkillDesc, int nSkillLevel, String_1400357E0* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pSkillDesc)
        return;
    *pColor = 0;
    const int nPercent = pSkillDesc->nDamagePercent;
    int nMin;
    int nMax;
    sub_00000001401C54D0(nVersion, pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0, nullptr);
    // The scaled maximum goes back into nMin, which is free once the scaled minimum is taken from it.
    int nScaledMin = nMin * nPercent / 128;
    nMin = nMax * nPercent / 128;
    int& nScaledMax = nMin;
    sub_00000001401C07A0(nVersion, pUnit, pSkillDesc, nSkillLevel, &nScaledMin, &nScaledMax, pColor);
    char szRange[32];
    int nTop = nScaledMin + 1;
    if (nScaledMin < nScaledMax)
        nTop = nScaledMax;
    sub_00000001401C0B90(szRange, nScaledMin, nTop);
    pText->assign(szRange, szRange[0] ? strlen(szRange) : 0);
}
