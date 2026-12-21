char* sub_0000000140C062C0(void* pOwner);   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140C158F0(void* pTarget, void* pValue, void* pUnused, bool bReset);   // 0x0000000140C158F0

// 0x0000000140C66FA0
void sub_0000000140C66FA0(void* pOwner, void* pValue, int nCode)
{
    if (nCode != 0)
    {
        char* pBase = sub_0000000140C062C0(pOwner);
        sub_0000000140C158F0(pBase + 0x50BAC0, pValue, nullptr, nCode == 0x2721);
    }
}
