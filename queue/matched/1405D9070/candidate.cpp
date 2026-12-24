struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

// Advances the shared state once per step: the inner steps when asked, then every step but the last and the last one.
// 0x00000001405D9070
void sub_00000001405D9070(void* pArg0, void* pArg1, int nCount, void* pArg3, void* pArg4, bool bInner, bool bOuter)
{
    if (nCount == 0)
        return;
    if (bInner)
    {
        for (int i = 2; i < nCount; ++i)
            sub_00000001407EA880();
    }
    if (bOuter)
    {
        int nLast = nCount - 1;
        for (long long i = 0; i < nLast; ++i)
            sub_00000001407EA880();
        sub_00000001407EA880();
    }
}
