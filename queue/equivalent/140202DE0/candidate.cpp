// Raises a skill description's lightning damage range by the player's lightning mastery percent (stat 0x14A).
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
    char pad[0x282];
    unsigned char element;              // 0x284
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

// The helpers defined inline have no call here: the link inlined them.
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

// 0x140116EB0's body
inline int MulDiv_140116EB0(int nValue, int nMultiplier, int nDivisor)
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

// 0x0000000140202DE0
void sub_0000000140202DE0(SkillDesc* pSkillDesc, int* pMin, int* pMax)
{
    if (!pSkillDesc || pSkillDesc->element != 2)
        return;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    const int nPercent = STATLIST_UnitGetStatValue(pPlayer, 0x14A, 0);
    if (!nPercent)
        return;
    const int nNewMin = *pMin + MulDiv_140116EB0(*pMin, nPercent, 100);
    struct W_nMax_5 { int v; }; W_nMax_5 w_nMax; w_nMax.v = *pMax; int& nMax = w_nMax.v;
    *pMin = nNewMin;
    *pMax = nMax + MulDiv_140116EB0(nMax, nPercent, 100);
}
