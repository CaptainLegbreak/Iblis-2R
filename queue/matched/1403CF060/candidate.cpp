// The helpers defined inline have no call here: the link inlined them.

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nMultiplier * nValue / nDivisor;
}

// A percentage of a maximum: at least 1, at most the maximum itself. The limits are macros and work the percentage out
// again each time.
// 0x00000001403CF060
int sub_00000001403CF060(int nMaximum, int nPercent)
{
    return D2_MIN(D2_MAX(DATATBLS_ApplyRatio(nMaximum, nPercent, 100), 1), nMaximum);
}
