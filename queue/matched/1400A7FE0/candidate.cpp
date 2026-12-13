struct Range_00000001400A50B0 { int nBase; int nUnused; int nStep; int nStart; };
extern Range_00000001400A50B0* g_0000000141E119A8;   // 0x0000000141E119A8
extern unsigned long long g_0000000141E119B0;   // 0x0000000141E119B0

// The inverse of 0x1400A50B0: the one-based step for a value, or 0 when no range covers it.
inline int sub_00000001400A7FE0_GetStep(int nValue)
{
    Range_00000001400A50B0* pRange = g_0000000141E119A8;
    Range_00000001400A50B0* pEnd = pRange + g_0000000141E119B0;
    for (; pRange != pEnd; ++pRange)
    {
        if (pRange->nBase <= nValue)
            return (nValue - pRange->nBase) / pRange->nStep + pRange->nStart;
    }
    return 0;
}

// 0x00000001400A7FE0
int sub_00000001400A7FE0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    if (nValue == 0)
    {
        return 100;
    }
    return sub_00000001400A7FE0_GetStep(nValue) - 1;
}
