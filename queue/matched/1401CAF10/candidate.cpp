// SKILLDESC_AppendMonsterDamageLine
// Skill description: the damage of the monster the skill summons, at its own level for the difficulty, raised by the skill's
// damage bonuses. Follows the Debug build's 0x1408594D0.

struct Record_1400670E0;
struct Object_1401B5340;
struct D2UnitStrc
{
    char unk0x00[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct MonStats_1401CAF10
{
    char unk0x00[0xFC];
    short aLevels[3];                       // 0xFC
};
struct D2MonStatsInitStrc
{
    int aUnk0x00[5];                        // 0x00
    int nMinD;                              // 0x14
    int nMaxD;                              // 0x18
    int aUnk0x1C[7];                        // 0x1C
};
struct SkillsTxt_1401CAF10
{
    char unk0x00[0x74];
    short aAuraStats[6];                    // 0x74
    char unk0x80[0x88 - 0x80];
    int aAuraStatCalcs[6];                  // 0x88
    char unk0xA0[0xBA - 0xA0];
    short aPassiveStats[14];                // 0xBA
    char unk0xD6[0xD8 - 0xD6];
    int aPassiveCalcs[14];                  // 0xD8
    short nSummon;                          // 0x110
};
struct Settings_077F30
{
    char unk0x00[0x60];
    int n60;                                // 0x60
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_0000000141C7909C;              // 0x0000000141C7909C
extern unsigned char g_0000000141C79044;    // 0x0000000141C79044
// iblis: differs it is the difficulty, 0 to 2, and indexes the monster's levels here
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int DATATBLS_CalculateMonsterStatsByLevel(unsigned char nVersion, int nMonsterId, int nGameType, int nDifficulty, int nLevel, int nFlags, D2MonStatsInitStrc* pInit, int nZero);   // 0x0000000140269640
// iblis: differs the definition promises that pInit is its only way to the data, which a caller has no use for
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
void sub_00000001401CA5A0(char* szText, int nMin, int nMax, int nArg4, unsigned short wLabel);   // 0x00000001401CA5A0

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

inline unsigned char CLIENT_GetDifficulty()
{
    return g_0000000141C79044;
}

inline int CLIENT_GetPlayerCount()
{
    switch (g_0000000141C7909C)
    {
    case 1:
    case 2:
        return g_0000000141D22448->n60;
    default:
        return 1;
    }
}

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


#define D2MAX(a, b) ((a) > (b) ? (a) : (b))

// 0x00000001401CAF10
void SKILLDESC_AppendMonsterDamageLine(D2UnitStrc* pUnit, char* szText, int nSkillId, SkillsTxt_1401CAF10* pSkillsTxtRecord, int nSkillLevel)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    MonStats_1401CAF10* pMonStatsTxtRecord = reinterpret_cast<MonStats_1401CAF10*>(sub_00000001400670E0(nVersion, pSkillsTxtRecord->nSummon));
    if (!pMonStatsTxtRecord)
        return;

    D2MonStatsInitStrc tInit = {};
    const int nLevel = pMonStatsTxtRecord->aLevels[CLIENT_GetDifficulty()];
    const int nDifficulty = CLIENT_GetDifficulty();
    const int nPlayers = CLIENT_GetPlayerCount();
    const int nMonsterId = pSkillsTxtRecord->nSummon;
    DATATBLS_CalculateMonsterStatsByLevel(nVersion, nMonsterId, nPlayers, nDifficulty, nLevel, 8, &tInit, 0);
    int nMin = tInit.nMinD;
    int nMax = tInit.nMaxD;
    int nPercent = 0;
    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxtRecord->aAuraStats[i] == 25)
            nPercent += sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->aAuraStatCalcs[i], nSkillId, nSkillLevel);
    }
    for (int i = 0; i < 14; ++i)
    {
        if (pSkillsTxtRecord->aPassiveStats[i] == 25)
            nPercent += sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->aPassiveCalcs[i], nSkillId, nSkillLevel);
    }
    if (nPercent)
    {
        nPercent = D2MAX(nPercent, -90);
        nMin += DATATBLS_ApplyRatio(nMin, nPercent, 100);
        nMax += DATATBLS_ApplyRatio(nMax, nPercent, 100);
    }
    sub_00000001401CA5A0(szText, nMin, nMax, 0, 0x10A0);
}
