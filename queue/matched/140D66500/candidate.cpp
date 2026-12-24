struct sub_0000000140D66500_Limits
{
    char pad0x00[0x3C];
    unsigned int nMax;                      // 0x3C
};

struct sub_0000000140D66500_First
{
    char pad0x00[0x38];
};

struct sub_0000000140D66500_Second
{
    char pad0x00[0x08];
};

struct sub_0000000140D66500_Object : sub_0000000140D66500_First, sub_0000000140D66500_Second
{
    char pad0x40[0x1D0 - 0x40];
    unsigned int nValue;                    // 0x1D0
    char pad0x1D4[0x1F0 - 0x1D4];
    sub_0000000140D66500_Limits* pLimits;   // 0x1F0
};

// 0x0000000140D66500
int sub_0000000140D66500(sub_0000000140D66500_Second* pSecond, unsigned int nValue)
{
    sub_0000000140D66500_Object* pThis = static_cast<sub_0000000140D66500_Object*>(pSecond);
    sub_0000000140D66500_Limits* pLimits = pThis->pLimits;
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
