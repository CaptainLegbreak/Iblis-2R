struct sub_0000000140DD33B0_Base
{
    void* pVtbl;
};

struct sub_0000000140DD33B0_Base0
{
    char aUnk00[0x38];
};

struct sub_0000000140DD33B0_Owner : sub_0000000140DD33B0_Base0, sub_0000000140DD33B0_Base
{
    char aUnk40[0x1F8 - 0x40];
    char aBuffer[8];                        // 0x1F8
};

int sub_0000000140DEDF30(sub_0000000140DD33B0_Owner* pOwner, void* pBuffer, unsigned long long nSize, void* pExtra);   // 0x0000000140DEDF30

// 0x0000000140DD33B0
int sub_0000000140DD33B0(sub_0000000140DD33B0_Base* pBase, void* pUnused, unsigned int nSize, void* pExtra)
{
    int nError = 0;
    sub_0000000140DD33B0_Owner* pOwner = static_cast<sub_0000000140DD33B0_Owner*>(pBase);
    int nResult = sub_0000000140DEDF30(pOwner, pOwner->aBuffer, nSize, pExtra);
    if (nResult < 0)
        nError = nResult == -0x8B ? 0x2B : 0x14;
    return nError;
}
