// Looks up a value for a type 1-4 under the lock; fails early when the system isn't started or the extra arguments are set.
// The unused fourth parameter keeps every home slot taken, so the out value lives in the frame.
extern bool g_0000000141D4ADF2;   // 0x0000000141D4ADF2

long sub_0000000141545AA0();   // 0x0000000141545AA0
void sub_0000000141545AD0();   // 0x0000000141545AD0
long sub_000000014153F240(unsigned int nType, int* pValue);   // 0x000000014153F240

// 0x000000014153DD90
long sub_000000014153DD90(unsigned int nType, int nFlags, int nReserved, void* pUnused)
{
    if (!(*(char*)&g_0000000141D4ADF2))
        return 0x80920005;
    if (nFlags != 0 || nReserved != 0 || nType - 1 > 3)
        return 0x80920001;
    if (sub_0000000141545AA0())
        return 0x809200FF;

    int nValue;
    long nResult = sub_000000014153F240(nType, &nValue);
    if (nResult < 0)
        nResult = nResult == 0x80010001 ? 0x80920004 : 0x809200FF;
    else
        nResult = nValue;
    sub_0000000141545AD0();
    return nResult;
}
