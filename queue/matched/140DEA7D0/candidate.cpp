struct sub_0000000140DEA7D0_Limits
{
    char pad0x00[0x3C];
    unsigned int nMax;                      // 0x3C
};

struct sub_0000000140DEA7D0_First
{
    char pad0x00[0x38];
};

struct sub_0000000140DEA7D0_Second
{
    char pad0x00[0x08];
};

struct sub_0000000140DEA7D0_Object : sub_0000000140DEA7D0_First, sub_0000000140DEA7D0_Second
{
    char pad0x40[0x1D0 - 0x40];
    unsigned int nValue;                    // 0x1D0
    char pad0x1D4[0x1F0 - 0x1D4];
    sub_0000000140DEA7D0_Limits* pLimits;   // 0x1F0
};

// 0x0000000140DEA7D0
int sub_0000000140DEA7D0(sub_0000000140DEA7D0_Second* pSecond, unsigned int nValue)
{
    sub_0000000140DEA7D0_Object* pThis = static_cast<sub_0000000140DEA7D0_Object*>(pSecond);
    sub_0000000140DEA7D0_Limits* pLimits = pThis->pLimits;
    if (pLimits == nullptr)
    {
        return 0x25;
    }
    if (nValue >= pLimits->nMax)
    {
        nValue = pLimits->nMax;
    }
    pThis->nValue = nValue;
    return 0;
}
