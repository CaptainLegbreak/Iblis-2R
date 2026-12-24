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
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void sub_00000001401C07A0(unsigned char nVersion, Unit* pUnit, SkillDesc* pSkill, int nLevel, int* pMin, int* pMax, int* pColor);   // 0x00000001401C07A0
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
int sub_000000014024E680(Unit* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024E680

// STATLIST_UnitGetStatValue, inlined by LTCG
inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(stats, (nStat << 16) + nLayer, pRecord);
}

// The range text: one more than the minimum when the maximum isn't above it.
__forceinline void SKILLDESC_DrawDamageRange(String_1400357E0* pText, int nMin, int nMax)
{
    char szRange[32];
    int nTop = nMin + 1;
    if (nMin < nMax)
        nTop = nMax;
    sub_00000001401C0B90(szRange, nMin, nTop);
    pText->assign(szRange, szRange[0] ? strlen(szRange) : 0);
}

// 0x00000001401C8BE0
void sub_00000001401C8BE0(unsigned char nVersion, Unit* pUnit, void* pSkill, SkillDesc* pSkillDesc, int nSkillLevel, String_1400357E0* pText, void* pUnused7, int* pColor)
{
    if (!pSkill || !pSkillDesc)
        return;

    int nMin = 0;
    int nMax = 0;
    const unsigned char nMode = g_0000000141D22448 ? g_0000000141D22448->n5C : 0;
    *pColor = 0;
    if (nMode == 1)
    {
        sub_00000001401C07A0(nVersion, pUnit, pSkillDesc, nSkillLevel, &nMin, &nMax, pColor);
        int nPercent = STATLIST_UnitGetStatValue(pUnit, 0x19, 0);
        nPercent = nPercent > -90 ? nPercent : -90;
        nMin += nMin * nPercent / 100;
        nMax += nMax * nPercent / 100;
        SKILLDESC_DrawDamageRange(pText, nMin, nMax);
    }
    else
    {
        sub_00000001401C07A0(nVersion, pUnit, pSkillDesc, nSkillLevel, &nMin, &nMax, pColor);
        const int nBonus = sub_000000014024E680(pUnit, pSkillDesc->nSkillId, nSkillLevel);
        nMin += nMin * nBonus / 100;
        nMax += nMax * nBonus / 100;
        SKILLDESC_DrawDamageRange(pText, nMin, nMax);
    }
}
