// SKILLDESC_DrawBoostedElemDamage (Iblis-Codex 0x004EB830, Source/D2Client/UI/SkillDesc.cpp): writes a skill's
// elemental damage range, raised by the unit's percent bonus, into the description text and gives its color.
#include <cstring>

struct StatList;
struct StatRecord;
struct Unit
{
    char pad000[0x88];
    StatList* stats;                    // 0x88
    char pad090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;     // 0x1BD
};
struct SkillDesc
{
    short nSkillId;                     // 0x00
};

struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                  // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void sub_0000000140203580(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x0000000140203580
void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
int sub_0000000140295640(Unit* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140295640

// STATLIST_UnitGetStatValue, inlined by LTCG
inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(stats, (nStat << 16) + nLayer, pRecord);
}

// The range text: one more than the minimum when the maximum isn't above it.
__forceinline void SKILLDESC_DrawDamageRange(String_140035890* pText, int nMin, int nMax)
{
    char szRange[32];
    int nTop = nMin + 1;
    if (nMin < nMax)
        nTop = nMax;
    sub_0000000140203970(szRange, nMin, nTop);
    pText->assign(szRange, szRange[0] ? strlen(szRange) : 0);
}

// 0x000000014020BB70
void sub_000000014020BB70(unsigned char nVersion, Unit* pUnit, void* pSkill, SkillDesc* pSkillDesc, int nSkillLevel, String_140035890* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pSkillDesc)
        return;

    int nMin = 0;
    int nMax = 0;
    const unsigned char nMode = g_0000000141E11688 ? g_0000000141E11688->n5C : 0;
    *pColor = 0;
    if (nMode == 1)
    {
        sub_0000000140203580(nVersion, pUnit, pSkillDesc, nSkillLevel, &nMin, &nMax, pColor);
        int nPercent = STATLIST_UnitGetStatValue(pUnit, 0x19, 0);
        nPercent = nPercent > -90 ? nPercent : -90;
        nMin += nMin * nPercent / 100;
        nMax += nMax * nPercent / 100;
        SKILLDESC_DrawDamageRange(pText, nMin, nMax);
    }
    else
    {
        sub_0000000140203580(nVersion, pUnit, pSkillDesc, nSkillLevel, &nMin, &nMax, pColor);
        const int nBonus = sub_0000000140295640(pUnit, pSkillDesc->nSkillId, nSkillLevel);
        nMin += nMin * nBonus / 100;
        nMax += nMax * nBonus / 100;
        SKILLDESC_DrawDamageRange(pText, nMin, nMax);
    }
}
