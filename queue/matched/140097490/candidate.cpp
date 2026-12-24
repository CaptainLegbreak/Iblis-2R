struct Range_00000001400947B0 { int nBase; int nUnused; int nStep; int nStart; };
extern Range_00000001400947B0* g_0000000141D22768;   // 0x0000000141D22768
extern unsigned long long g_0000000141D22770;   // 0x0000000141D22770

// The inverse of 0x1400947B0: the one-based step for a value, or 0 when no range covers it.
inline int sub_0000000140097490_GetStep(int nValue)
{
    Range_00000001400947B0* pRange = g_0000000141D22768;
    Range_00000001400947B0* pEnd = pRange + g_0000000141D22770;
    for (; pRange != pEnd; ++pRange)
    {
        if (pRange->nBase <= nValue)
            return (nValue - pRange->nBase) / pRange->nStep + pRange->nStart;
    }
    return 0;
}

// 0x0000000140097490
int sub_0000000140097490(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    if (nValue == 0)
    {
        return 100;
    }
    return sub_0000000140097490_GetStep(nValue) - 1;
}
