struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

// Advances the shared state once per step: the inner steps when asked, then every step but the last and the last one.
// 0x0000000140648A20
void sub_0000000140648A20(void* pArg0, void* pArg1, int nCount, void* pArg3, void* pArg4, bool bInner, bool bOuter)
{
    if (nCount == 0)
        return;
    if (bInner)
    {
        for (int i = 2; i < nCount; ++i)
            sub_000000014085BA30();
    }
    if (bOuter)
    {
        int nLast = nCount - 1;
        for (long long i = 0; i < nLast; ++i)
            sub_000000014085BA30();
        sub_000000014085BA30();
    }
}
