// MONSTERUNIQUE_CalculatePercentage (0x0000000140116EB0), inlined here for the table factors.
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
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0

extern const int g_000000014164C538[11];   // 0x000000014164C538
extern const int g_000000014164C568[11];   // 0x000000014164C568

inline int Min(int a, int b) { return a < b ? a : b; }
inline int GetFactor(const int* pTable, int nIndex) { if (nIndex >= 11) nIndex = 10; return pTable[nIndex]; }
// SUNITDMG_ComputeExperienceGain's level-difference step (D2MOO, credit): scales the experience by how far the
// attacker's and defender's levels are apart.
// 0x000000014039CB60
int sub_000000014039CB60(int nAttackerLevel, int nDefenderLevel, int nExperience)
{
    int nResult = nExperience;
    if (nDefenderLevel <= nAttackerLevel)
    {
        int nIndex = nAttackerLevel - nDefenderLevel;
        if (nIndex >= 11)
            nIndex = 10;
        int nFactor = g_000000014164C538[nIndex];
        if (nFactor != 256)
            nResult = CalculatePercentage(nExperience, nFactor, 256);
    }
    else if (nAttackerLevel < 25 || nDefenderLevel <= 0)
    {
        int nIndex = nDefenderLevel - nAttackerLevel;
        if (nIndex >= 11)
            nIndex = 10;
        struct W_nFactor_4 { int v; }; W_nFactor_4 w_nFactor; w_nFactor.v = g_000000014164C568[nIndex];
        if (w_nFactor.v != 256)
            nResult = CalculatePercentage2(nExperience, w_nFactor.v, 256);
    }
    else
    {
        nResult = sub_0000000140116EB0(nExperience, nAttackerLevel, nDefenderLevel);
    }
    return nResult;
}
