struct Range_00000001400947B0 { int nBase; int nUnused; int nStep; int nStart; };
extern Range_00000001400947B0* g_0000000141D22768;   // 0x0000000141D22768
extern unsigned long long g_0000000141D22770;   // 0x0000000141D22770

// 0x00000001400947B0
int sub_00000001400947B0(int nValue)
{
    Range_00000001400947B0* pRange = g_0000000141D22768;
    Range_00000001400947B0* pEnd = pRange + g_0000000141D22770;
    for (; pRange != pEnd; ++pRange)
    {
        if (pRange->nStart <= nValue)
            return (nValue - pRange->nStart) * pRange->nStep + pRange->nBase;
    }
    return 0;
}
