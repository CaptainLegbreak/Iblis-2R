// Looks up a value for a type 1-4 under the lock; fails early when the system isn't started or the extra arguments are set.
// The unused fourth parameter keeps every home slot taken, so the out value lives in the frame.
extern bool g_0000000141C5BBF2;   // 0x0000000141C5BBF2

long sub_00000001414B7460();   // 0x00000001414B7460
void sub_00000001414B7490();   // 0x00000001414B7490
long sub_00000001414B0C00(unsigned int nType, int* pValue);   // 0x00000001414B0C00

// 0x00000001414AF750
long sub_00000001414AF750(unsigned int nType, int nFlags, int nReserved, void* pUnused)
{
    if (!(*(char*)&g_0000000141C5BBF2))
        return 0x80920005;
    if (nFlags != 0 || nReserved != 0 || nType - 1 > 3)
        return 0x80920001;
    if (sub_00000001414B7460())
        return 0x809200FF;

    int nValue;
    long nResult = sub_00000001414B0C00(nType, &nValue);
    if (nResult < 0)
        nResult = nResult == 0x80010001 ? 0x80920004 : 0x809200FF;
    else
        nResult = nValue;
    sub_00000001414B7490();
    return nResult;
}
