// A skill description's damage range scaled by the description's percent (in 128ths), passed through the elemental
// adjustment 0x140203580 and written into the text with its color.
#include <cstring>
struct Unit;
struct SkillDesc
{
    char pad000[0x24D];
    unsigned char nDamagePercent;           // 0x24D
};
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_0000000140208460(unsigned char nVersion, Unit* pUnit, int* pMin, int* pMax, int* pColor, int nUnk6, int nUnk7, void* pSkill, int nUnk9, void* pWeapon);   // 0x0000000140208460
// iblis: differs with the arguments that this caller sets up
void sub_0000000140203580(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x0000000140203580

// 0x00000001402092C0
void sub_00000001402092C0(unsigned char nVersion, Unit* pUnit, void* pSkill, SkillDesc* pSkillDesc, int nSkillLevel, String_140035890* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pSkillDesc)
        return;
    *pColor = 0;
    const int nPercent = pSkillDesc->nDamagePercent;
    int nMin;
    int nMax;
    sub_0000000140208460(nVersion, pUnit, &nMin, &nMax, pColor, 0, 0, pSkill, 0, nullptr);
    // The scaled maximum goes back into nMin, which is free once the scaled minimum is taken from it.
    int nScaledMin = nMin * nPercent / 128;
    nMin = nMax * nPercent / 128;
    int& nScaledMax = nMin;
    sub_0000000140203580(nVersion, pUnit, pSkillDesc, nSkillLevel, &nScaledMin, &nScaledMax, pColor);
    char szRange[32];
    int nTop = nScaledMin + 1;
    if (nScaledMin < nScaledMax)
        nTop = nScaledMax;
    sub_0000000140203970(szRange, nScaledMin, nTop);
    pText->assign(szRange, szRange[0] ? strlen(szRange) : 0);
}
