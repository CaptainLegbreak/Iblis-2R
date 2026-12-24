struct sub_0000000140A4F3F0Strc
{
    char pad0[0x108];
    int nValue;
    char pad10C[0x13C - 0x10C];
    int nOverride;
};

// 0x0000000140A4F3F0
void sub_0000000140A4F3F0(sub_0000000140A4F3F0Strc* p, int nValue, int* pResult)
{
    if (*pResult > 0)
        return;

    if (p->nOverride > 0)
    {
        *pResult = p->nOverride;
        return;
    }

    if (nValue < 0)
    {
        *pResult = 1;
        return;
    }

    p->nValue = nValue;
}
