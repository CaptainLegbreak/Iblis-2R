// MONSTERUNIQUE_CalculatePercentage (0x00000001400F5E80), inlined here for the table factors.
inline int CalculatePercentage(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor <= nValue >> 4)
            return nValue / nDivisor * nMultiplier;
        return (int)((long long)nValue * nMultiplier / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}
inline int CalculatePercentage2(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nMultiplier * nValue / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nMultiplier * nValue / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}
int sub_00000001400F5E80(int nValue, int nMultiplier, int nDivisor);   // 0x00000001400F5E80

extern const int g_0000000141572700[11];   // 0x0000000141572700
extern const int g_00000001415726D0[11];   // 0x00000001415726D0

inline int Min(int a, int b) { return a < b ? a : b; }
inline int GetFactor(const int* pTable, int nIndex) { if (nIndex >= 11) nIndex = 10; return pTable[nIndex]; }
// SUNITDMG_ComputeExperienceGain's level-difference step (D2MOO, credit): scales the experience by how far the
// attacker's and defender's levels are apart.
// 0x0000000140351640
int sub_0000000140351640(int nAttackerLevel, int nDefenderLevel, int nExperience)
{
    int nResult = nExperience;
    if (nDefenderLevel <= nAttackerLevel)
    {
        int nIndex = nAttackerLevel - nDefenderLevel;
        if (nIndex >= 11)
            nIndex = 10;
        int nFactor = g_0000000141572700[nIndex];
        if (nFactor != 256)
            nResult = CalculatePercentage(nExperience, nFactor, 256);
    }
    else if (nAttackerLevel < 25 || nDefenderLevel <= 0)
    {
        int nIndex = nDefenderLevel - nAttackerLevel;
        if (nIndex >= 11)
            nIndex = 10;
        struct W_nFactor_4 { int v; }; W_nFactor_4 w_nFactor; w_nFactor.v = g_00000001415726D0[nIndex];
        if (w_nFactor.v != 256)
            nResult = CalculatePercentage2(nExperience, w_nFactor.v, 256);
    }
    else
    {
        nResult = sub_00000001400F5E80(nExperience, nAttackerLevel, nDefenderLevel);
    }
    return nResult;
}
