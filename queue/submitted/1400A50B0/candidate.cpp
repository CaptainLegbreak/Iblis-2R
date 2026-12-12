struct Range_00000001400A50B0 { int nBase; int nUnused; int nStep; int nStart; };
extern Range_00000001400A50B0* g_0000000141E119A8;   // 0x0000000141E119A8
extern unsigned long long g_0000000141E119B0;   // 0x0000000141E119B0

// 0x00000001400A50B0
int sub_00000001400A50B0(int nValue)
{
    Range_00000001400A50B0* pRange = g_0000000141E119A8;
    Range_00000001400A50B0* pEnd = pRange + g_0000000141E119B0;
    for (; pRange != pEnd; ++pRange)
    {
        if (pRange->nStart <= nValue)
            return (nValue - pRange->nStart) * pRange->nStep + pRange->nBase;
    }
    return 0;
}
