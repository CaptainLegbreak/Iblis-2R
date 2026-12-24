char* sub_0000000140B8B7B0(void* pOwner);   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140B9AC30(void* pTarget, void* pValue, void* pUnused, bool bReset);   // 0x0000000140B9AC30

// 0x0000000140BEBB90
void sub_0000000140BEBB90(void* pOwner, void* pValue, int nCode)
{
    if (nCode != 0)
    {
        char* pBase = sub_0000000140B8B7B0(pOwner);
        sub_0000000140B9AC30(pBase + 0x50BAC0, pValue, nullptr, nCode == 0x2721);
    }
}
